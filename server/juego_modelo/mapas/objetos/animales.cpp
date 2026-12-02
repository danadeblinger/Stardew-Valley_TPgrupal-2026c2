#include "animales.h"

#include "server/juego_modelo/mapas/gestores/colisiones_mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_items_suelo.h"

Animales::Animales(ObjetosMundo& objetos, const ColisionesMapa& colisiones,
                   GestorItemsSuelo& items_suelo, const ConfiguracionJuego& config):
        objetos(objetos),
        colisiones(colisiones),
        items_suelo(items_suelo),
        config(config),
        siguiente_id(INICIO_ID_ANIMAL) {}

uint32_t Animales::agregar(TipoObjeto especie, const Hitbox& hitbox) {
    const uint32_t id = siguiente_id++;
    const ConfigAnimal& cfg = (especie == TipoObjeto::VACA) ? config.get_animales().vaca :
                                                              config.get_animales().gallina;
    animales.try_emplace(id, especie, cfg);

    ObjetoMundo obj{id, especie, hitbox, true};
    obj.clickeable = this;
    obj.enviar_como_objeto = false;
    objetos.agregar(obj);
    return id;
}
void Animales::quitar(uint32_t id) {
    animales.erase(id);
    objetos.quitar(id);
}

void Animales::cargar(const DataAnimal& data) {
    const Hitbox hitbox(Posicion(data.x, data.y), TAMANIO_TILE, TAMANIO_TILE);
    const uint32_t id = agregar(data.tipo, hitbox);
    animales.at(id).cargar_data(data);
}

uint8_t Animales::contar(TipoObjeto especie) const {
    uint8_t total = 0;
    for (const auto& [id, animal]: animales) {
        if (animal.get_especie() == especie) {
            ++total;
        }
    }
    return total;
}

std::vector<uint32_t> Animales::ids_de_especie(TipoObjeto especie, uint8_t max_cantidad) const {
    std::vector<uint32_t> ids;
    for (const auto& [id, animal]: animales) {
        if (animal.get_especie() == especie) {
            ids.push_back(id);
            if (ids.size() == max_cantidad) {
                break;
            }
        }
    }
    return ids;
}

void Animales::interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) {
    const auto it = animales.find(id);
    if (it != animales.end()) {
        it->second.interactuar(jugador, resultado);
    }
}

void Animales::actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                          ResultadoAccionCliente& resultado) {
    for (auto& [id, animal]: animales) {
        ObjetoMundo* obj = objetos.buscar(id);
        if (obj != nullptr) {
            animal.actualizar(id, obj->hitbox, delta_time, colisiones, items_suelo, jugadores,
                              resultado);
        }
    }
}

void Animales::al_terminar_dia() {
    for (auto& [id, animal]: animales) {
        animal.al_terminar_dia();
    }
}

void Animales::cuidar_todos(Jugador& jugador, ResultadoAccionCliente& resultado) {
    for (auto& [id, animal]: animales) {
        animal.cuidar(jugador, resultado);
    }
}

std::vector<AnimalDTO> Animales::get_dtos() const {
    std::vector<AnimalDTO> dtos;
    for (const auto& [id, animal]: animales) {
        const ObjetoMundo* obj = objetos.buscar(id);
        if (obj != nullptr) {
            dtos.push_back(animal.get_dto(id, obj->hitbox));
        }
    }
    return dtos;
}

std::vector<DataAnimal> Animales::obtener_datos() const {
    std::vector<DataAnimal> datos;
    for (const auto& [id, animal]: animales) {
        const ObjetoMundo* obj = objetos.buscar(id);
        if (obj != nullptr) {
            datos.push_back(animal.obtener_data(obj->hitbox));
        }
    }
    return datos;
}
