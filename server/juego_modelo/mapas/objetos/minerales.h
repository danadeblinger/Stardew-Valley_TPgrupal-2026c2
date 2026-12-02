#ifndef MINERALES_H
#define MINERALES_H

#include <cstdint>
#include <string>
#include <unordered_map>

#include "server/juego_modelo/interactuables/mineral.h"
#include "server/juego_modelo/mapas/estructura/spawns.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"
#include "server/juego_modelo/utiles/RNG.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"

class GestorCombate;
class GestorItemsSuelo;

class Minerales: public Clickeable, public Trabajable {
private:
    const std::string& nombre_mapa;
    ObjetosMundo& objetos;
    GestorItemsSuelo& items_suelo;
    GestorCombate& combate;
    const ConfiguracionJuego& config;
    RNG& rng;
    uint32_t siguiente_id;
    std::unordered_map<uint32_t, Mineral> minerales;

    void soltar_recurso(TipoObjeto recurso, const Posicion& pos, const Jugador& jugador,
                        ResultadoAccionCliente& resultado);

public:
    Minerales(const std::string& nombre_mapa, ObjetosMundo& objetos, GestorItemsSuelo& items_suelo,
              GestorCombate& combate, const ConfiguracionJuego& config, RNG& rng);

    void agregar(const SpawnMineral& spawn);
    void limpiar();

    void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) override;
    bool responde_a(uint32_t id, TipoObjeto herramienta) const override;
    bool trabajar(uint32_t id, TipoObjeto herramienta, Jugador& jugador,
                  ResultadoAccionCliente& resultado) override;
};

#endif
