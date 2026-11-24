#include "cofre.h"

#include "common/common_mensajes.h"

Cofre::Cofre(uint32_t id, const Hitbox& hitbox, const std::string& nombre_nombre_duenio):
        Interactuable(id, TipoInteractuable::COFRE, TipoObjeto::NINGUNO, true, hitbox),
        nombre_duenio(nombre_nombre_duenio),
        inventario_cofre(INVENTARIO_COFRE_CAPACIDAD, APILAMIENTO_MAXIMO) {}

void Cofre::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {

    if (!pertenece_a(jugador.get_nombre())) {
        MensajeChat msj{TipoChat::ERROR, "ERROR", "Este cofre no te pertenece."};
        resultado.a_jugador(jugador.get_id(), msj);
        return;
    }

    resultado.a_jugador(jugador.get_id(), CofreAbiertoMensaje{this->get_dto()});
}

bool Cofre::pertenece_a(const std::string& nombre_jugador) const {
    return nombre_duenio.empty() || nombre_duenio == nombre_jugador;
}

bool Cofre::guardar(const std::string& nombre_jugador, TipoObjeto objeto, Calidad calidad,
                    uint8_t cantidad) {
    if (!pertenece_a(nombre_jugador)) {
        return false;
    }
    return inventario_cofre.guardar(objeto, calidad, cantidad);
}

std::optional<Casillero> Cofre::retirar(const std::string& nombre_jugador, uint8_t indice,
                                        uint8_t cantidad) {
    if (!pertenece_a(nombre_jugador)) {
        return std::nullopt;
    }
    return inventario_cofre.retirar(indice, cantidad);
}

CofreDTO Cofre::get_dto() const {
    CofreDTO dto;
    dto.id = this->get_id();
    dto.inventario = inventario_cofre.get_dto();
    return dto;
}

void Cofre::recibir_deposito(Jugador& jugador, uint8_t casillero, uint8_t cantidad,
    ResultadoAccionCliente& resultado) {
    if (!pertenece_a(jugador.get_nombre())) {
        resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::ERROR, "ERROR", "Este cofre no te pertenece."});
        return;
    }
    const std::optional<Casillero> retirado = jugador.retirar_objeto(casillero, cantidad);
    if (!retirado) {
        resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::ERROR, "ERROR",
            "El casillero está vacío o no tiene esa cantidad."});
        return;
    }
    if (!guardar(jugador.get_nombre(), retirado->objeto, retirado->calidad, retirado->cantidad)) {
        jugador.guardar_objeto(retirado->objeto, retirado->calidad, retirado->cantidad);
        resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::ERROR, "ERROR", "El cofre está lleno."});
        return;
    }
    resultado.a_jugador(jugador.get_id(), CofreAbiertoMensaje{get_dto()});
    resultado.a_jugador(jugador.get_id(),
    InventarioActualizadoMensaje{jugador.get_inventario_dto()});
}

void Cofre::entregar_retiro(Jugador& jugador, uint8_t casillero, uint8_t cantidad,
    ResultadoAccionCliente& resultado) {
    const std::optional<Casillero> retirado = retirar(jugador.get_nombre(), casillero, cantidad);
    if (!retirado) {
        resultado.a_jugador(
            jugador.get_id(),
            MensajeChat{TipoChat::ERROR, "ERROR",
                "No se pudo retirar: casillero vacío, cantidad inválida o cofre ajeno."});
        return;
    }
    if (!jugador.guardar_objeto(retirado->objeto, retirado->calidad, retirado->cantidad)) {
        guardar(jugador.get_nombre(), retirado->objeto, retirado->calidad, retirado->cantidad);
        resultado.a_jugador(jugador.get_id(),
            MensajeChat{TipoChat::ERROR, "ERROR", "Tu inventario está lleno."});
        return;
    }
    resultado.a_jugador(jugador.get_id(), CofreAbiertoMensaje{get_dto()});
    resultado.a_jugador(jugador.get_id(),
    InventarioActualizadoMensaje{jugador.get_inventario_dto()});
}

DataCofre Cofre::obtener_data() const {
    const Posicion pos = get_hitbox().get_posicion();
    DataCofre data;
    data.x = pos.get_x();
    data.y = pos.get_y();
    data.duenio = nombre_duenio;
    data.inventario = inventario_cofre.get_dto();
    return data;
}

void Cofre::cargar_data(const DataCofre& data) {
    inventario_cofre.cargar_desde(data.inventario);
}

TipoObjeto Cofre::get_tipo_para_cliente() const {
    return TipoObjeto::COFRE;
}
