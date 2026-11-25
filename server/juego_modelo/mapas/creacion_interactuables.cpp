#include "creacion_interactuables.h"

#include <stdexcept>

#include "server/juego_modelo/interactuables/cofre.h"
#include "server/juego_modelo/interactuables/cofre_mazmorra.h"
#include "server/juego_modelo/interactuables/mineral.h"
#include "server/juego_modelo/interactuables/npc.h"
#include "server/juego_modelo/interactuables/trampa.h"
#include "server/juego_modelo/interactuables/mueble_set.h"
#include "server/juego_modelo/interactuables/cama.h"


CreacionInteractuables::CreacionInteractuables(const ConfiguracionJuego& config,
                                               const RegistroObjetos& registro, RNG& rng):
        config(config),
        registro(registro),
        rng(rng),
        id_npc(INICIO_ID_NPC),
        id_cofre(INICIO_ID_COFRE),
        id_trampa(INICIO_ID_TRAMPA),
        id_mineral(INICIO_ID_MINERAL),
        id_mueble_set(INICIO_ID_MUEBLE_SET),
        id_cama(INICIO_ID_CAMA) {}

std::vector<TipoObjeto> CreacionInteractuables::ids_de(CategoriaObjeto categoria) const {
    std::vector<TipoObjeto> ids;
    for (const InfoObjeto* info: registro.de_categoria(categoria)) {
        ids.push_back(info->id);
    }
    return ids;
}

std::unique_ptr<Interactuable> CreacionInteractuables::crear_trampa(const SpawnTrampa& spawn) {
    const ConfigTrampas& cfg = config.get_trampas();
    const ConfigTrampa& cfg_trampa =
            (spawn.tipo == TipoObjeto::TRAMPA_PINCHES) ? cfg.pinches : cfg.lanzallamas;
    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    return std::make_unique<Trampa>(id_trampa++, spawn.tipo, hitbox, cfg_trampa, spawn.orientacion);
}


std::unique_ptr<Interactuable> CreacionInteractuables::crear_cofre_mazmorra( const SpawnCofre& spawn) {
    const ConfigCofres& cfg = config.get_cofres();
    const uint32_t oro = static_cast<uint32_t>(rng.obtener_entre(static_cast<int>(cfg.oro_minimo), static_cast<int>(cfg.oro_maximo)));
    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    return std::make_unique<CofreMazmorra>(id_cofre++, hitbox, oro);
}

std::unique_ptr<Interactuable> CreacionInteractuables::crear_mineral(const SpawnMineral& spawn) {
    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    return std::make_unique<Mineral>(id_mineral++, hitbox, spawn.tipo);
}

std::unique_ptr<Interactuable> CreacionInteractuables::crear_npc(const SpawnNpc& spawn) {
    const Posicion pies(spawn.posicion.get_x() + (TAMANIO_TILE - NPC_ANCHO_HITBOX) / 2,
                        spawn.posicion.get_y() + TAMANIO_TILE - NPC_ALTO_HITBOX);
    const Hitbox hitbox(pies, NPC_ANCHO_HITBOX, NPC_ALTO_HITBOX);

    switch (spawn.tipo) {
        case TipoObjeto::NPC_MARNIE:
            return std::make_unique<Npc>(id_npc++, spawn.tipo, hitbox, registro, "Marnie",
                                         "Hola! Soy Marnie, la ganadera del pueblo.",
                                         ids_de(CategoriaObjeto::ANIMAL),
                                         std::vector<CategoriaObjeto>{CategoriaObjeto::ANIMAL});
        case TipoObjeto::NPC_CLINT:
            return std::make_unique<Npc>(id_npc++, spawn.tipo, hitbox, registro, "Clint",
                                         "Soy Clint, el herrero. Compro todos tus minerales.",
                                         std::vector<TipoObjeto>{},
                                         std::vector<CategoriaObjeto>{CategoriaObjeto::MINERAL});
        case TipoObjeto::NPC_PIERRE:
            return std::make_unique<Npc>(
                    id_npc++, spawn.tipo, hitbox, registro, "Pierre",
                    "Bienvenido a Pierre's General Store. Semillas y cosechas.",
                    ids_de(CategoriaObjeto::SEMILLA),
                    std::vector<CategoriaObjeto>{CategoriaObjeto::PRODUCTO_GRANJA});
        
        case TipoObjeto::NPC_ROBIN: {
            std::vector<TipoObjeto> catalogo_robin = ids_de(CategoriaObjeto::DECORATIVO);
            catalogo_robin.push_back(TipoObjeto::COFRE);
            return std::make_unique<Npc>(id_npc++, spawn.tipo, hitbox, registro, "Robin",
                "Hola, soy Robin, la carpintera. Mirá mi catálogo.",
                    catalogo_robin, std::vector<CategoriaObjeto>{});
        }
        default:
            throw std::invalid_argument("Tipo de npc desconocido");
    }
}

std::unique_ptr<Interactuable> CreacionInteractuables::crear_cofre_guardado(const DataCofre& data) {
    const float tamanio = static_cast<float>(TAMANIO_TILE);
    const Hitbox hitbox(Posicion(data.x, data.y), tamanio, tamanio);
    auto cofre = std::make_unique<Cofre>(id_cofre++, hitbox, data.duenio);
    cofre->cargar_data(data);
    return cofre;
}
std::unique_ptr<Interactuable> CreacionInteractuables::crear_mueble_set(const SpawnSetComunitario& spawn) {
    return std::make_unique<MuebleSet>(id_mueble_set++, spawn.id_set, spawn.zona);
}

std::unique_ptr<Interactuable> CreacionInteractuables::crear_cama( const Hitbox& zona, const std::string& duenio, const Posicion& punto_aparicion) {
    return std::make_unique<Cama>(id_cama++, zona, duenio, punto_aparicion);
}