#include "objetos_mundo.h"

void ObjetosMundo::agregar(const ObjetoMundo& obj) { objetos.emplace(obj.id, obj); }

void ObjetosMundo::quitar(uint32_t id) { objetos.erase(id); }

void ObjetosMundo::limpiar() { objetos.clear(); }

ObjetoMundo* ObjetosMundo::buscar(uint32_t id) {
    const auto it = objetos.find(id);
    return it == objetos.end() ? nullptr : &it->second;
}

const ObjetoMundo* ObjetosMundo::buscar(uint32_t id) const {
    const auto it = objetos.find(id);
    return it == objetos.end() ? nullptr : &it->second;
}

ObjetoMundo* ObjetosMundo::en_zona(const Hitbox& zona) {
    for (auto& [id, obj]: objetos) {
        if (obj.hitbox.colisiona_con(zona)) {
            return &obj;
        }
    }
    return nullptr;
}

bool ObjetosMundo::hay_en_zona(const Hitbox& zona) const {
    for (const auto& [id, obj]: objetos) {
        if (obj.hitbox.colisiona_con(zona)) {
            return true;
        }
    }
    return false;
}

bool ObjetosMundo::bloquea_en(const Hitbox& hitbox, uint32_t id_ignorado) const {
    for (const auto& [id, obj]: objetos) {
        if (id != id_ignorado && obj.bloquea && hitbox.colisiona_con(obj.hitbox)) {
            return true;
        }
    }
    return false;
}

void ObjetosMundo::agregar_a_snapshot(std::vector<ObjetoAgregadoMensaje>& salida) const {
    for (const auto& [id, obj]: objetos) {
        if (!obj.enviar_como_objeto) {
            continue;
        }
        const Posicion& pos = obj.hitbox.get_posicion();
        salida.push_back(ObjetoAgregadoMensaje{id, obj.tipo, pos.get_x(), pos.get_y(),
                                               obj.estado, obj.orientacion});
    }
}
