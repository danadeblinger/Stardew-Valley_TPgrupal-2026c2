#ifndef MINERALES_H
#define MINERALES_H

#include <cstdint>
#include <unordered_map>

#include "server/juego_modelo/interactuables/mineral.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"
#include "server/juego_modelo/mapas/estructura/spawns.h"

class MundoMapa;

class Minerales: public Clickeable, Trabajable {
private:
    MundoMapa& mundo;
    ObjetosMundo& objetos;
    uint32_t siguiente_id;
    std::unordered_map<uint32_t, Mineral> minerales;

public:
    Minerales(MundoMapa& mundo, ObjetosMundo& objetos);

    void agregar(const SpawnMineral& spawn);
    void limpiar();

    void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) override;
    bool responde_a(uint32_t id, TipoObjeto herramienta) const override;
    bool trabajar(uint32_t id, TipoObjeto herramienta, Jugador& jugador,
                             ResultadoAccionCliente& resultado) override;
};

#endif