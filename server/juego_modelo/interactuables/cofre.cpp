#include "server/juego_modelo/interactuables/cofre.h"

Cofre::Cofre(const std::string& duenio):
        nombre_duenio(duenio), inventario_cofre(INVENTARIO_COFRE_CAPACIDAD, APILAMIENTO_MAXIMO) {}

bool Cofre::pertenece_a(const std::string& nombre_jugador) const {
    return nombre_duenio.empty() || nombre_duenio == nombre_jugador;
}

bool Cofre::guardar(const std::string& nombre_jugador, TipoObjeto objeto, Calidad calidad,
                    uint8_t cantidad) {
    return pertenece_a(nombre_jugador) && inventario_cofre.guardar(objeto, calidad, cantidad);
}

std::optional<Casillero> Cofre::retirar(const std::string& nombre_jugador, uint8_t indice,
                                        uint8_t cantidad) {
    if (!pertenece_a(nombre_jugador)) {
        return std::nullopt;
    }
    return inventario_cofre.retirar(indice, cantidad);
}

bool Cofre::hay_lugar_para(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const {
    return inventario_cofre.hay_lugar_para(objeto, calidad, cantidad);
}

std::optional<Casillero> Cofre::obtener(uint8_t casillero) const {
    return inventario_cofre.obtener(casillero);
}

CofreDTO Cofre::get_dto(uint32_t id) const {
    CofreDTO dto;
    dto.id = id;
    dto.inventario = inventario_cofre.get_dto();
    return dto;
}

DataCofre Cofre::obtener_data(const Hitbox& hitbox) const {
    const Posicion pos = hitbox.get_posicion();
    DataCofre data;
    data.x = pos.get_x();
    data.y = pos.get_y();
    data.duenio = nombre_duenio;
    data.inventario = inventario_cofre.get_dto();
    return data;
}

void Cofre::cargar_data(const DataCofre& data) { inventario_cofre.cargar_desde(data.inventario); }
