#ifndef NIVEL_CAVERNA_H
#define NIVEL_CAVERNA_H

#include <cstdint>
#include <unordered_map>

#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/caverna/nivel_generado.h"
#include "server/juego_modelo/mapas/estructura/mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_combate.h"
#include "server/juego_modelo/mapas/gestores/gestor_items_suelo.h"
#include "server/juego_modelo/mapas/objetos/minerales.h"
#include "server/juego_modelo/mapas/objetos/objetos_fijos.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"
#include "server/juego_modelo/mapas/objetos/trampas.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/RNG.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"

class MundoMapa;

class NivelCaverna {
private:
    MundoMapa& mundo;
    const Mapa& mapa;
    const ConfiguracionJuego& config;
    RNG& rng;

    ObjetosMundo& objetos;
    ObjetosFijos& objetos_fijos;
    Minerales& minerales;
    Trampas& trampas;
    GestorCombate& combate;
    GestorItemsSuelo& items_suelo;

    uint32_t nivel_actual;
    bool habia_jugadores;
    bool subir_nivel_pendiente;

    bool hay_jugadores_en_mapa(const std::unordered_map<uint32_t, Jugador>& jugadores) const;
    void vaciar();
    void cargar();
    void reiniciar();
    void subir(std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado);

public:
    NivelCaverna(MundoMapa& mundo, const Mapa& mapa, const ConfiguracionJuego& config, RNG& rng,
                 ObjetosMundo& objetos, ObjetosFijos& objetos_fijos, Minerales& minerales,
                 Trampas& trampas, GestorCombate& combate, GestorItemsSuelo& items_suelo);

    void instanciar(const NivelGenerado& nivel);
    void inicializar();
    void resolver(std::unordered_map<uint32_t, Jugador>& jugadores,
                  ResultadoAccionCliente& resultado);
    bool solicitar_subida();
    uint32_t get_nivel_actual() const;
};

#endif
