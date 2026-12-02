#ifndef OBJETOS_FIJOS_H
#define OBJETOS_FIJOS_H

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/mapas/estructura/spawns.h"
#include "server/persistencia/datos_persistencia.h"

#include "objetos_mundo.h"

struct MuebleSet {
    uint32_t id;
    IdSet id_set;
};
struct Cama {
    uint32_t id;
    std::string duenio;
    Posicion punto_aparicion;
};

struct CofreMazmorra {
    uint32_t id;
    uint32_t oro;
    bool abierto = false;
};


class ObjetosFijos: public Clickeable {
private:
    ObjetosMundo& objetos;
    uint32_t id_mueble_set;
    uint32_t id_cama;
    uint32_t id_cofre_mazmorra;
    std::vector<MuebleSet> muebles_set;
    std::vector<Cama> camas;
    std::vector<CofreMazmorra> cofres_mazmorra;

    void cargar_cama(const DataCama& data);

public:
    explicit ObjetosFijos(ObjetosMundo& objetos);

    void agregar_mueble_set(IdSet id_set, const Hitbox& zona);
    std::optional<IdSet> obtener_set(uint32_t id) const;

    uint32_t agregar_cama(const Hitbox& zona, const std::string& duenio,
                          const Posicion& punto_aparicion);
    void cargar_camas(const std::vector<DataCama>& datos);

    std::optional<Posicion> punto_aparicion_cama(const std::string& duenio) const;
    std::vector<DataCama> obtener_datos_camas() const;

    void agregar_cofre_mazmorra(const SpawnCofre& spawn, uint32_t oro);
    void limpiar_mazmorra();

    void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) override;
};

#endif
