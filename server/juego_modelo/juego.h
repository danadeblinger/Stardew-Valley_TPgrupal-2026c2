#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include <unordered_map>

#include "gestor_mapas.h"
#include "common/common_dtos.h"
#include <vector>
#include <utility>
#include "jugador.h"
#include "resultado_comando.h"

class Juego {
private:
    const GestorMapas& gestor_mapas;  
    std::unordered_map<uint32_t, Jugador> jugadores;

    bool hay_jugador_cerca(const Posicion& punto) const;
    Posicion elegir_spawn(const Mapa& mapa) const;

    bool colisiona_con_otra_personaje(uint32_t id, const std::string& nombre_mapa, const Hitbox& hitbox_futura) const;

public:
    explicit Juego(const GestorMapas& gestor_mapas);

    ResultadoComando crear_jugador(uint32_t id_jugador);
    void remover_jugador(uint32_t id_jugador);

    void iniciar_movimiento_jugador(uint32_t id_jugador, Direccion direccion);
    void detener_movimiento_jugador(uint32_t id_jugador);

    std::vector<uint32_t> ids_en_mapa(const std::string& nombre_mapa) const;
    std::vector<uint32_t> ids_jugadores() const;
    JuegoSnapshot get_snapshot() const;
    ResultadoComando actualizar(float delta_time);
};

#endif
