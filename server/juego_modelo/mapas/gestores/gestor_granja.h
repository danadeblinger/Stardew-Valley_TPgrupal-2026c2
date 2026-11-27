#ifndef GESTOR_GRANJA_H
#define GESTOR_GRANJA_H

#include <cstdint>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/interactuables/interactuable.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/persistencia/datos_persistencia.h"

class Jugador;
class MundoMapa;

struct DatosCultivo {
    TipoObjeto fruto;
    uint8_t dias_crecimiento;
    uint8_t riegos_requeridos;
    bool tolera_riego;
    bool recosechable;
    uint8_t dias_recosecha;
};

class GestorGranja {
public:
    using Interactuables = std::unordered_map<uint32_t, std::unique_ptr<Interactuable>>;

private:
    MundoMapa& mundo;
    const Interactuables& interactuables;
    uint32_t id_cultivo;
    uint32_t id_animal;

    std::optional<DatosCultivo> datos_cultivo(TipoObjeto semilla) const;
    Hitbox hitbox_de_animal(TipoObjeto especie, const Posicion& pos) const;
    bool crear_cultivo(Jugador& jugador, uint8_t casillero, const Hitbox& zona,
                       const DatosCultivo& datos, ResultadoAccionCliente& resultado);

    uint8_t contar_animales(TipoObjeto especie) const;
    std::optional<Posicion> buscar_posicion_animal(TipoObjeto especie) const;


public:
    GestorGranja(MundoMapa& mundo, const Interactuables& interactuables);

    bool cavar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x,
                    uint16_t tile_y, ResultadoAccionCliente& resultado);
    bool regar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);

    bool animal_puede_ocupar(const Hitbox& hitbox_animal, uint32_t id_animal_actual) const;
    bool puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const;
    bool agregar_animal(TipoObjeto especie, uint8_t cantidad);
    bool vender_animales(TipoObjeto especie, uint8_t cantidad, ResultadoAccionCliente& resultado);

    void cargar_cultivo(const DataCultivo& data);
    void cargar_animal(const DataAnimal& data);

    void cuidar_todos(TipoInteractuable tipo, Jugador& jugador, ResultadoAccionCliente& resultado);

    bool esta_en_sector_animal(const Hitbox& hitbox, TipoObjeto especie) const;

    std::vector<AnimalDTO> get_animales_dto() const;
};

#endif
