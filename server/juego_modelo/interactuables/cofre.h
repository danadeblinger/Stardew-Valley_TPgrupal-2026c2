#ifndef COFRE_H
#define COFRE_H

#include <cstdint>
#include <optional>
#include <string>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/entidades/inventario.h"
#include "server/persistencia/datos_persistencia.h"

class Cofre {
private:
    std::string nombre_duenio;
    Inventario inventario_cofre;

public:
    explicit Cofre(const std::string& duenio);

    bool pertenece_a(const std::string& nombre_jugador) const;
    bool guardar(const std::string& nombre_jugador, TipoObjeto objeto, Calidad calidad,
                 uint8_t cantidad);
    std::optional<Casillero> retirar(const std::string& nombre_jugador, uint8_t indice,
                                     uint8_t cantidad);
    bool hay_lugar_para(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const;
    std::optional<Casillero> obtener(uint8_t casillero) const;

    CofreDTO get_dto(uint32_t id) const;
    DataCofre obtener_data(const Hitbox& hitbox) const;
    void cargar_data(const DataCofre& data);
};

#endif
