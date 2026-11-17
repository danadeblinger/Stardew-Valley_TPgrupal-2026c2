#include "cultivo.h"

#include "server/juego_modelo/RNG.h"
#include "server/juego_modelo/jugador.h"

Cultivo::Cultivo(uint32_t id, const Hitbox& hitbox, TipoObjeto fruto,
                 uint8_t dias_totales, uint8_t riegos_requeridos, bool tolera_riego,
                 bool recosechable, uint8_t dias_recosecha):
        Interactuable(id, TipoInteractuable::CULTIVO, fruto, false, hitbox),
        tipo_fruto(fruto),
        dias_crecimiento(0),
        dias_totales(dias_totales),
        riegos_actuales(0),
        riegos_por_dia(riegos_requeridos),
        tolera_saltear_riego(tolera_riego),
        es_recosechable(recosechable),
        dias_recosecha_extra(dias_recosecha),
        dias_desde_ultima_cosecha(0),
        salto_riego_ayer(false),
        dias_retraso_riego(0),
        dias_listo_sin_cosechar(0),
        calidad_actual(Calidad::BASE),
        cosechado(false),
        tiempo_sin_regar(0),
        tiempo_listo_sin_cosechar(0),
        aviso_riego_enviado(false) {}


Calidad Cultivo::calcular_calidad_final() {
    int calidad = 5;  // Comenzamos con calidad perfecta

    int penalizacion_riego =
            static_cast<int>(tiempo_sin_regar / SEGUNDOS_POR_PENALIZACION_SIN_RIEGO);
    int penalizacion_cosecha =
            static_cast<int>(tiempo_listo_sin_cosechar / SEGUNDOS_POR_PENALIZACION_SIN_RIEGO);

    calidad -= penalizacion_riego;
    calidad -= penalizacion_cosecha;

    calidad -= dias_retraso_riego;
    calidad -= dias_listo_sin_cosechar;

    if (calidad < 1) {
        calidad = 1;
    }

    RNG rng;
    int tirada = rng.obtener_entre(0, 99);

    if (calidad >= 5) {
        if (tirada < 50) {
            return Calidad::PERFECTA;
        } else if (tirada < 80) {
            return Calidad::EXCELENTE;
        } else {
            return Calidad::INCREIBLE;
        }
    } else if (calidad == 4) {
        if (tirada < 40) {
            return Calidad::EXCELENTE;
        } else if (tirada < 80) {
            return Calidad::INCREIBLE;
        } else {
            return Calidad::PERFECTA;
        }
    } else if (calidad == 3) {
        if (tirada < 60) {
            return Calidad::BUENO;
        } else {
            return Calidad::EXCELENTE;
        }
    } else if (calidad == 2) {
        if (tirada < 70) {
            return Calidad::BUENO;
        } else {
            return Calidad::BASE;
        }
    } else {
        return Calidad::BASE;
    }
}

void Cultivo::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {

    if (cosechado || !esta_listo()) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "Este cultivo aún no está listo para cosechar."});
        return;
    }

    calidad_actual = calcular_calidad_final();

    if (!jugador.tiene_lugar_para_objeto(tipo_fruto, calidad_actual, 1)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "No tienes espacio en el inventario para cosechar esto."});
        return;
    }

    jugador.guardar_objeto(tipo_fruto, calidad_actual, 1);
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});

    if (es_recosechable) {
        dias_crecimiento = dias_totales - dias_recosecha_extra;
        riegos_actuales = 0;
        dias_listo_sin_cosechar = 0;
        dias_retraso_riego = 0;
        tiempo_sin_regar = 0;
        tiempo_listo_sin_cosechar = 0;
        aviso_riego_enviado = false;

        resultado.a_mapa(jugador.get_mapa(), ObjetoActualizadoMensaje{id, get_estado()});
    } else {
        cosechado = true;
    }
}

bool Cultivo::necesita_riego() const { return !esta_listo() && riegos_actuales < riegos_por_dia; }

bool Cultivo::esta_listo() const { return dias_crecimiento >= dias_totales; }
bool Cultivo::regar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (esta_listo()) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR",
                            "Este cultivo ya esta listo para cosechar."});
        return false;
    }
    if (riegos_actuales >= riegos_por_dia) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR",
                            "Este cultivo ya tiene todos los riegos de hoy."});
        return false;
    }

    riegos_actuales++;
    tiempo_sin_regar = 0;
    aviso_riego_enviado = false;

    if (riegos_actuales >= riegos_por_dia) {
        dias_crecimiento++;
        if (esta_listo()) {
            resultado.a_mapa(
                    jugador.get_mapa(),
                    NotificacionMensaje{TipoNotificacion::CULTIVO_LISTO, id});
        }
    } else {
        resultado.a_mapa(
                jugador.get_mapa(),
                NotificacionMensaje{TipoNotificacion::NECESITA_RIEGO, id});
    }
    resultado.a_mapa(
            jugador.get_mapa(),
            ObjetoActualizadoMensaje{id, get_estado()});

    return true;
}

void Cultivo::al_terminar_dia(ResultadoAccionCliente& /* resultado*/) {
    if (esta_listo()) {
        dias_listo_sin_cosechar++;
    } else if (riegos_actuales < riegos_por_dia) {
        if (tolera_saltear_riego && !salto_riego_ayer) {
            salto_riego_ayer = true;
        } else {
            dias_retraso_riego++;
            salto_riego_ayer = false;
        }
    } else {
        salto_riego_ayer = false;
    }

    riegos_actuales = 0;
    aviso_riego_enviado =
            false;  // Al empezar el nuevo día, se habilita el aviso de riego pendiente
}

void Cultivo::actualizar(float dt, MundoMapa& mapa, ResultadoAccionCliente& resultado) {
    if (cosechado) {
        return;
    }

    if (esta_listo()) {
        // Acumula tiempo desde que está listo y no lo cosecharon
        tiempo_listo_sin_cosechar += dt;
        return;
    }

    if (necesita_riego()) {
        tiempo_sin_regar += dt;  // Cuánto tarda en ser regada
        if (!aviso_riego_enviado) {
            resultado.a_mapa(mapa.obtener_nombre(),
                             NotificacionMensaje{TipoNotificacion::NECESITA_RIEGO, id});
            aviso_riego_enviado = true;
        }
    }
}

EstadoObjeto Cultivo::get_estado() const {
    if (esta_listo()) {
        return (tipo_fruto == TipoObjeto::PAPA) ? EstadoObjeto::ETAPA_6 : EstadoObjeto::ETAPA_5;
    }
    if (dias_totales == 0) {
        return EstadoObjeto::ETAPA_0;
    }
    float progreso = static_cast<float>(dias_crecimiento) / static_cast<float>(dias_totales);
    // La papa tiene 7 etapas (0 a 6).
    // Los otros cultivos tienen 6 etapas (0 a 5).
    const int ultima_etapa = (tipo_fruto == TipoObjeto::PAPA) ? 6 : 5;

    uint8_t etapa = static_cast<uint8_t>(progreso * ultima_etapa);

    if (etapa >= ultima_etapa) {
        etapa = ultima_etapa - 1;
    }

    return static_cast<EstadoObjeto>(etapa);
}

bool Cultivo::debe_ser_eliminado() const { return cosechado; }

bool Cultivo::responde_a_herramienta(TipoObjeto herramienta) const {
    return herramienta == TipoObjeto::REGADERA && !esta_listo();
}
