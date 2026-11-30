#ifndef OBJETOS_MUNDO_H
#define OBJETOS_MUNDO_H

#include <cstdint>
#include <unordered_map>
#include <vector>

#include "common/common_dtos.h"
#include "server/juego_modelo/mapas/objetos/objeto_mundo.h"

class ObjetosMundo {
private:
    std::unordered_map<uint32_t, ObjetoMundo> objetos;

public:
    void agregar(const ObjetoMundo& obj);
    void quitar(uint32_t id);
    void limpiar();

    ObjetoMundo* buscar(uint32_t id);
    const ObjetoMundo* buscar(uint32_t id) const;
    ObjetoMundo* en_zona(const Hitbox& zona);
    bool hay_en_zona(const Hitbox& zona) const;
    bool bloquea_en(const Hitbox& hitbox, uint32_t id) const;
    void agregar_a_snapshot(std::vector<ObjetoAgregadoMensaje>& salida) const;
};

#endif
