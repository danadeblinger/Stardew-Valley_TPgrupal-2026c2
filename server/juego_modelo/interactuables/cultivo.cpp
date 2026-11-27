#include "cultivo.h"

#include <algorithm>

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
    const int penalizacion_riego = static_cast<int>(tiempo_sin_regar / SEGUNDOS_POR_PENALIZACION_SIN_RIEGO);
    const int penalizacion_cosecha = static_cast<int>(tiempo_listo_sin_cosechar / SEGUNDOS_POR_PENALIZACION_SIN_RIEGO);
    const int puntos = std::max(CALIDAD_PUNTOS_MINIMOS,
    
    CALIDAD_PUNTOS_INICIALES - penalizacion_riego - penalizacion_cosecha -

    dias_retraso_riego - dias_listo_sin_cosechar);

    RNG rng;

    return calidad_segun_tirada(puntos, rng.obtener_entre(0, TIRADA_MAXIMA));
}

Calidad Cultivo::calidad_segun_tirada(int puntos, int tirada) const {
    switch (puntos) {
        case CALIDAD_PUNTOS_INICIALES:
            if (tirada < UMBRAL_5_PERFECTA) {
                return Calidad::PERFECTA;
            }
            return tirada < UMBRAL_5_EXCELENTE ? Calidad::EXCELENTE : Calidad::INCREIBLE;
        
        case CALIDAD_PUNTOS_ALTOS:
            if (tirada < UMBRAL_4_EXCELENTE) {
                return Calidad::EXCELENTE;
             }
            return tirada < UMBRAL_4_INCREIBLE ? Calidad::INCREIBLE : Calidad::PERFECTA;
        
        case CALIDAD_PUNTOS_MEDIOS:
            return tirada < UMBRAL_3_BUENO ? Calidad::BUENO : Calidad::EXCELENTE;
        
        case CALIDAD_PUNTOS_BAJOS:
            return tirada < UMBRAL_2_BUENO ? Calidad::BUENO : Calidad::BASE;
        
        default:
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

void Cultivo::actualizar(float dt, MundoMapa& mapa,const std::unordered_map<uint32_t, Jugador>& /*jugadores*/, ResultadoAccionCliente& resultado) {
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
            resultado.a_mapa(mapa.get_nombre(),
                             NotificacionMensaje{TipoNotificacion::NECESITA_RIEGO, id});
            aviso_riego_enviado = true;
        }
    }
}

EstadoObjeto Cultivo::get_estado() const {
    const int etapas = (tipo_fruto == TipoObjeto::PAPA) ? ETAPAS_PAPA : ETAPAS_CULTIVO_COMUN;
    const int ultima_etapa = etapas - 1;
    if (esta_listo()) {
        return static_cast<EstadoObjeto>(ultima_etapa);
    }
    if (dias_totales == 0) {
        return EstadoObjeto::ETAPA_0;
    }
    const float progreso = static_cast<float>(dias_crecimiento) / static_cast<float>(dias_totales);
    // La papa tiene 7 etapas (0 a 6).
    // Los otros cultivos tienen 6 etapas (0 a 5).
    uint8_t etapa = static_cast<uint8_t>(progreso * ultima_etapa);

    if (etapa >= ultima_etapa) {
        etapa = ultima_etapa - 1;
    }

    return static_cast<EstadoObjeto>(etapa);
}

// Riega hasta completar los riegos de hoy (cada regar() resetea tiempo_sin_regar, asi sale mejor calidad)
void Cultivo::cuidar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    while (necesita_riego() && regar(jugador, resultado)) {}
}

bool Cultivo::debe_ser_eliminado() const { return cosechado; }

bool Cultivo::responde_a_herramienta(TipoObjeto herramienta) const {
    return herramienta == TipoObjeto::REGADERA && !esta_listo();
}

void Cultivo::cargar_data(const DataCultivo& data) {
    dias_crecimiento = data.dias_actuales;
    riegos_actuales = data.riegos_hoy;
    salto_riego_ayer = data.salto_riego_ayer;
    dias_retraso_riego = data.dias_retraso_riego;
    dias_listo_sin_cosechar = data.dias_listo_sin_cosechar;
    tiempo_sin_regar = data.tiempo_sin_regar;
    tiempo_listo_sin_cosechar = data.tiempo_listo_sin_cosechar;
}

DataCultivo Cultivo::obtener_data() const {
    const Posicion pos = get_hitbox().get_posicion();
    DataCultivo data;
    data.x = pos.get_x();
    data.y = pos.get_y();
    data.fruto = tipo_fruto;
    data.dias_crecimiento = dias_totales;
    data.dias_actuales = dias_crecimiento;
    data.riegos_requeridos = riegos_por_dia;
    data.riegos_hoy = riegos_actuales;
    data.tolera_riego = tolera_saltear_riego;
    data.recosechable = es_recosechable;
    data.dias_recosecha = dias_recosecha_extra;
    data.salto_riego_ayer = salto_riego_ayer;
    data.dias_retraso_riego = dias_retraso_riego;
    data.dias_listo_sin_cosechar = dias_listo_sin_cosechar;
    data.tiempo_sin_regar = tiempo_sin_regar;
    data.tiempo_listo_sin_cosechar = tiempo_listo_sin_cosechar;
    return data;
}