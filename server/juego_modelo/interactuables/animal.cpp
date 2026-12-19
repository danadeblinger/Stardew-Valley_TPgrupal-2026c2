#include "server/juego_modelo/interactuables/animal.h"

#include "server/juego_modelo/mapas/gestores/colisiones_mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_items_suelo.h"

Animal::Animal(TipoObjeto especie, const ConfigAnimal& cfg):
        especie(especie),
        direccion(Direccion::ABAJO),
        esta_moviendo(false),
        velocidad(cfg.velocidad),
        tiempo_hasta_cambiar(0),
        producto(especie == TipoObjeto::VACA ? TipoObjeto::LECHE : TipoObjeto::HUEVO),
        dias_para_producir(cfg.dias_produccion),
        dias_sin_producir(0),
        producto_listo(false),
        aviso_pendiente(false) {}

TipoObjeto Animal::get_especie() const { return especie; }

void Animal::caminar(uint32_t id, Hitbox& hitbox, float dt, const ColisionesMapa& colisiones,
                     const std::unordered_map<uint32_t, Jugador>& jugadores) {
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
        const Posicion pos_actual = hitbox.get_posicion();
        const Posicion futura_pos = pos_actual.trasladar(direccion, velocidad * dt);
        Hitbox hb_futura = hitbox;
        hb_futura.actualizar_posicion(futura_pos);
        if (colisiones.animal_puede_ocupar(hb_futura, id, jugadores)) {
            hitbox.actualizar_posicion(futura_pos);
        } else {
            esta_moviendo = false;
        }
    }
}

void Animal::manejar_producto_listo(uint32_t id, const Hitbox& hitbox,
                                    GestorItemsSuelo& items_suelo,
                                    ResultadoAccionCliente& resultado) {
    if (!producto_listo) {
        return;
    }
    if (especie == TipoObjeto::GALLINA) {
        items_suelo.soltar(producto, 1, hitbox.get_posicion(), resultado);
        resultado.a_todos(AccionRealizadaMensaje{id, AccionAnimada::PONER_HUEVO, direccion});
        producto_listo = false;
        dias_sin_producir = 0;
        return;
    }
    if (aviso_pendiente) {
        aviso_pendiente = false;
        resultado.a_todos(NotificacionMensaje{TipoNotificacion::VACA_LISTA, id});
    }
}

void Animal::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (especie == TipoObjeto::GALLINA) {
        resultado.envio_error_a(jugador.get_id(), MSG_GALLINAS_HUEVOS);
        return;
    }
    if (!producto_listo) {
        resultado.envio_error_a(jugador.get_id(), MSG_VACA_SIN_LECHE);
        return;
    }
    if (!jugador.tiene_lugar_para_objeto(producto, Calidad::BASE, 1)) {
        resultado.envio_error_a(jugador.get_id(), MSG_SIN_ESPACIO);
        return;
    }

    jugador.guardar_objeto(producto, Calidad::BASE, 1);
    producto_listo = false;
    resultado.a_todos(AccionRealizadaMensaje{id_en_mapa, AccionAnimada::ORDENAR, direccion});
    dias_sin_producir = 0;
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
}

void Animal::actualizar(uint32_t id, Hitbox& hitbox, float delta_time,
                        const ColisionesMapa& colisiones, GestorItemsSuelo& items_suelo,
                        const std::unordered_map<uint32_t, Jugador>& jugadores,
                        ResultadoAccionCliente& resultado) {
    id_en_mapa = id;
    caminar(id, hitbox, delta_time, colisiones, jugadores);
    manejar_producto_listo(id, hitbox, items_suelo, resultado);
}

void Animal::cuidar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (especie == TipoObjeto::VACA && producto_listo) {
        interactuar(jugador, resultado);
    }
}

void Animal::al_terminar_dia() {
    if (producto_listo) {
        return;
    }
    dias_sin_producir++;
    if (dias_sin_producir >= dias_para_producir) {
        producto_listo = true;
        if (especie == TipoObjeto::VACA) {
            aviso_pendiente = true;
        }
        dias_sin_producir = 0;
    }
}

AnimalDTO Animal::get_dto(uint32_t id, const Hitbox& hitbox) const {
    const Posicion pos = hitbox.get_posicion();
    return AnimalDTO{id, especie, pos.get_x(), pos.get_y(), direccion, esta_moviendo};
}

DataAnimal Animal::obtener_data(const Hitbox& hitbox) const {
    DataAnimal data;
    const Posicion pos = hitbox.get_posicion();
    data.x = pos.get_x();
    data.y = pos.get_y();
    data.tipo = especie;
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
