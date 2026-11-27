#include "animal.h"

#include "server/juego_modelo/jugador.h"

Animal::Animal(uint32_t id, TipoObjeto especie, const Hitbox& hitbox):
        Interactuable(id, TipoInteractuable::ANIMAL, especie, true, hitbox),
        direccion(Direccion::ABAJO),
        esta_moviendo(false),
        velocidad(especie == TipoObjeto::VACA ? VELOCIDAD_VACA : VELOCIDAD_GALLINA),
        tiempo_hasta_cambiar(0),
        producto(especie == TipoObjeto::VACA ? TipoObjeto::LECHE : TipoObjeto::HUEVO),
        dias_para_producir(especie == TipoObjeto::VACA ? DIAS_PARA_PRODUCIR_LECHE :
                                                         DIAS_PARA_PRODUCIR_HUEVO),
        dias_sin_producir(0),
        producto_listo(false),
        aviso_pendiente(false) {}

void Animal::caminar(float dt, MundoMapa& mundo, const std::unordered_map<uint32_t, Jugador>& jugadores) {
    tiempo_hasta_cambiar -= dt;
    if (tiempo_hasta_cambiar <= 0) {
        esta_moviendo = !esta_moviendo;
        if (esta_moviendo) {
            const Direccion direcciones[] = {Direccion::ARRIBA, Direccion::ABAJO,
                                             Direccion::IZQUIERDA, Direccion::DERECHA};
            direccion = direcciones[rng.obtener_entre(0, 3)];
        }
        tiempo_hasta_cambiar =
                rng.obtener_entre(TIEMPO_MIN_HASTA_CAMBIAR_ACCION, TIEMPO_MAX_HASTA_CAMBIAR_ACCION);
    }

    if (esta_moviendo) {
        Posicion pos_actual = hitbox.get_posicion();
        Posicion futura_pos = pos_actual.trasladar(direccion, velocidad * dt);
        Hitbox hb_futura = hitbox;
        hb_futura.actualizar_posicion(futura_pos);
        if (mundo.animal_puede_ocupar(hb_futura, id, jugadores)) {
            hitbox.actualizar_posicion(futura_pos);
        } else {
            esta_moviendo = false;
        }
    }
}

void Animal::manejar_producto_listo(MundoMapa& mundo, ResultadoAccionCliente& resultado) {
    if (!producto_listo) {
        return;
    }

    if (subtipo == TipoObjeto::GALLINA) {
        mundo.soltar_item(producto, 1, hitbox.get_posicion(), resultado);
        producto_listo = false;
        dias_sin_producir = 0;
        return;
    }

    if (aviso_pendiente) {
        aviso_pendiente = false;
        resultado.a_mapa(mundo.get_nombre(),
                         NotificacionMensaje{TipoNotificacion::VACA_LISTA, id});
    }
}


void Animal::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (subtipo == TipoObjeto::GALLINA) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "Las gallinas dejan sus huevos en el suelo, camina sobre "
                                        "ellos para recogerlos."});
        return;
    }

    if (!producto_listo) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "Esta vaca todavia no tiene leche para entregar."});
        return;
    }
    if (!jugador.tiene_lugar_para_objeto(producto, Calidad::BASE, 1)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR",
                                                          "No tienes espacio en el inventario."});
        return;
    }

    jugador.guardar_objeto(producto, Calidad::BASE, 1);
    producto_listo = false;
    dias_sin_producir = 0;

    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
}


void Animal::actualizar(float delta_time, MundoMapa& mundo, const std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado) {
    caminar(delta_time, mundo, jugadores);
    manejar_producto_listo(mundo, resultado);
}

void Animal::cuidar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (subtipo == TipoObjeto::VACA && producto_listo) {
        interactuar(jugador, resultado);
    }
}

void Animal::al_terminar_dia(ResultadoAccionCliente& /*resultado*/) {
    if (producto_listo) {
        return;
    }
    dias_sin_producir++;

    if (dias_sin_producir >= dias_para_producir) {
        producto_listo = true;
        if (subtipo == TipoObjeto::VACA) {
            aviso_pendiente = true;
        }
        dias_sin_producir = 0;
    }
}

std::optional<AnimalDTO> Animal::get_animal_dto() const {
    const Posicion pos = hitbox.get_posicion();
    return AnimalDTO{id, subtipo, pos.get_x(), pos.get_y(), direccion, esta_moviendo};
}

DataAnimal Animal::obtener_data() const {
    DataAnimal data;
    const Posicion pos = hitbox.get_posicion();
    data.x = pos.get_x();
    data.y = pos.get_y();
    data.tipo = subtipo;
    data.dias_sin_producir = dias_sin_producir;
    data.producto_listo = producto_listo;
    data.aviso_pendiente = aviso_pendiente;
    return data;
}

void Animal::cargar_data(const DataAnimal& data) {
    dias_sin_producir = data.dias_sin_producir;
    producto_listo = data.producto_listo;
    aviso_pendiente = data.aviso_pendiente;
}