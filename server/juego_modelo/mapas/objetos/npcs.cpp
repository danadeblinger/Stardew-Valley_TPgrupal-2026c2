#include "npcs.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>

Npcs::Npcs(ObjetosMundo& objetos, const RegistroObjetos& registro):
        objetos(objetos), registro(registro), siguiente_id(INICIO_ID_NPC) {}

std::vector<TipoObjeto> Npcs::ids_de(CategoriaObjeto categoria) const {
    const std::vector<const InfoObjeto*> infos = registro.de_categoria(categoria);
    std::vector<TipoObjeto> ids;
    ids.reserve(infos.size());
    std::transform(infos.begin(), infos.end(), std::back_inserter(ids),
                   [](const InfoObjeto* info) { return info->id; });
    return ids;
}

void Npcs::agregar(const SpawnNpc& spawn) {
    const uint32_t id = siguiente_id++;
    const Posicion pies(spawn.posicion.get_x() + (TAMANIO_TILE - NPC_ANCHO_HITBOX) / 2,
                        spawn.posicion.get_y() + TAMANIO_TILE - NPC_ALTO_HITBOX);
    const Hitbox hitbox(pies, NPC_ANCHO_HITBOX, NPC_ALTO_HITBOX);

    switch (spawn.tipo) {
        case TipoObjeto::NPC_MARNIE:
            npcs.try_emplace(id, spawn.tipo, registro, NOMBRE_NPC_MARNIE, SALUDO_NPC_MARNIE,
                             ids_de(CategoriaObjeto::ANIMAL),
                             std::vector<CategoriaObjeto>{CategoriaObjeto::ANIMAL});
            break;
        case TipoObjeto::NPC_CLINT:
            npcs.try_emplace(id, spawn.tipo, registro, NOMBRE_NPC_CLINT, SALUDO_NPC_CLINT,
                             std::vector<TipoObjeto>{},
                             std::vector<CategoriaObjeto>{CategoriaObjeto::MINERAL});
            break;
        case TipoObjeto::NPC_PIERRE:
            npcs.try_emplace(id, spawn.tipo, registro, NOMBRE_NPC_PIERRE, SALUDO_NPC_PIERRE,
                             ids_de(CategoriaObjeto::SEMILLA),
                             std::vector<CategoriaObjeto>{CategoriaObjeto::PRODUCTO_GRANJA});
            break;
        case TipoObjeto::NPC_ROBIN: {
            std::vector<TipoObjeto> catalogo_robin = ids_de(CategoriaObjeto::DECORATIVO);
            catalogo_robin.push_back(TipoObjeto::COFRE);
            npcs.try_emplace(id, spawn.tipo, registro, NOMBRE_NPC_ROBIN, SALUDO_NPC_ROBIN,
                             catalogo_robin, std::vector<CategoriaObjeto>{});
            break;
        }
        default:
            throw std::invalid_argument("Tipo de npc desconocido");
    }


    ObjetoMundo obj{id, spawn.tipo, hitbox, true};
    obj.clickeable = this;
    objetos.agregar(obj);
}

Npc* Npcs::buscar(uint32_t id) {
    const auto it = npcs.find(id);
    return it == npcs.end() ? nullptr : &it->second;
}

void Npcs::al_terminar_dia() {
    for (auto& [id, npc]: npcs) {
        npc.al_terminar_dia();
    }
}

void Npcs::interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) {
    Npc* npc = buscar(id);
    if (npc != nullptr) {
        npc->saludar(id, jugador, resultado);
    }
}
