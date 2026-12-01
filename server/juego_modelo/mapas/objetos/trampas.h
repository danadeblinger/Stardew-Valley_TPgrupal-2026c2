#ifndef TRAMPAS_H
#define TRAMPAS_H

#include <cstdint>
#include <string>
#include <unordered_map>

#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/interactuables/trampa.h"
#include "server/juego_modelo/mapas/estructura/spawns.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"

class Trampas: public Clickeable {
private:
    const std::string& nombre_mapa;
    ObjetosMundo& objetos;
    uint32_t siguiente_id;
    std::unordered_map<uint32_t, Trampa> trampas;

public:
    Trampas(const std::string& nombre_mapa, ObjetosMundo& objetos);

    void agregar(const SpawnTrampa& spawn, const ConfigTrampas& config);
    void limpiar();

    void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                    ResultadoAccionCliente& resultado);
};

#endif
