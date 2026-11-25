#ifndef CREACION_INTERACTUABLES_H
#define CREACION_INTERACTUABLES_H

#include <cstdint>
#include <memory>
#include <vector>

#include "common/common_constantes.h"
#include "server/juego_modelo/RNG.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/juego_modelo/interactuables/interactuable.h"
#include "server/juego_modelo/mapas/spawns.h"
#include "server/juego_modelo/registro_objetos.h"
#include "server/persistencia/datos_persistencia.h"

class CreacionInteractuables {
private:
    const ConfiguracionJuego& config;
    const RegistroObjetos& registro;
    RNG& rng;

    uint32_t id_npc;
    uint32_t id_cofre;
    uint32_t id_trampa;
    uint32_t id_mineral;
    uint32_t id_mueble_set;
    uint32_t id_cama;

    std::vector<TipoObjeto> ids_de(CategoriaObjeto categoria) const;

public:
    CreacionInteractuables(const ConfiguracionJuego& config, const RegistroObjetos& registro, RNG& rng);

    std::unique_ptr<Interactuable> crear_trampa(const SpawnTrampa& spawn);
    std::unique_ptr<Interactuable> crear_cofre_mazmorra(const SpawnCofre& spawn);
    std::unique_ptr<Interactuable> crear_mineral(const SpawnMineral& spawn);
    std::unique_ptr<Interactuable> crear_npc(const SpawnNpc& spawn);
    std::unique_ptr<Interactuable> crear_cofre_guardado(const DataCofre& data);
    std::unique_ptr<Interactuable> crear_mueble_set(const SpawnSetComunitario& spawn);
    std::unique_ptr<Interactuable> crear_cama(const Hitbox& zona, const std::string& duenio, const Posicion& punto_aparicion);
 
};

#endif