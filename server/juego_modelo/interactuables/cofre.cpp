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
