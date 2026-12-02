#ifndef NPCS_H
#define NPCS_H

#include <cstdint>
#include <unordered_map>
#include <vector>

#include "server/juego_modelo/interactuables/npc.h"
#include "server/juego_modelo/mapas/estructura/spawns.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"
#include "server/juego_modelo/utiles/registro_objetos.h"

class Npcs: public Clickeable {
private:
    ObjetosMundo& objetos;
    const RegistroObjetos& registro;
    uint32_t siguiente_id;
    std::unordered_map<uint32_t, Npc> npcs;

    std::vector<TipoObjeto> ids_de(CategoriaObjeto categoria) const;

public:
    Npcs(ObjetosMundo& objetos, const RegistroObjetos& registro);

    void agregar(const SpawnNpc& spawn);
    Npc* buscar(uint32_t id);
    void al_terminar_dia();

    void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) override;
};

#endif
