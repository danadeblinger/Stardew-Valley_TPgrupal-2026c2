#ifndef COLISIONES_MAPA_H
#define COLISIONES_MAPA_H

#include <cstdint>
#include <unordered_map>

#include "server/juego_modelo/entidades/enemigos/enemigo.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/estructura/mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_combate.h"
#include "server/juego_modelo/mapas/gestores/gestor_decoraciones.h"
#include "server/juego_modelo/mapas/gestores/gestor_items_suelo.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"

class ColisionesMapa {
private:
    const Mapa& mapa;
    const ObjetosMundo& objetos;
    const GestorDecoraciones& decoraciones;
    const GestorItemsSuelo& items_suelo;
    const GestorCombate& combate;

    bool colisiona_con_jugadores(const Hitbox& hitbox, const Jugador* ignorado,
                                 const std::unordered_map<uint32_t, Jugador>& jugadores) const;

public:
    ColisionesMapa(const Mapa& mapa, const ObjetosMundo& objetos,
                   const GestorDecoraciones& decoraciones, const GestorItemsSuelo& items_suelo,
                   const GestorCombate& combate);

    bool esta_libre_de_obstaculos(const Hitbox& hitbox, uint32_t id_objeto =0) const;

    bool jugador_puede_ocupar(const Hitbox& hitbox, const Jugador& jugador,
                              const std::unordered_map<uint32_t, Jugador>& jugadores) const;
    bool enemigo_puede_ocupar(const Hitbox& hitbox, const Enemigo& enemigo,
                              const std::unordered_map<uint32_t, Jugador>& jugadores) const;
    bool animal_puede_ocupar(const Hitbox& hitbox, uint32_t id_animal,
                             const std::unordered_map<uint32_t, Jugador>& jugadores) const;

    bool hay_objetos_en(const Hitbox& zona) const;
    bool hay_jugadores_en(const Hitbox& zona,
                          const std::unordered_map<uint32_t, Jugador>& jugadores) const;

    Posicion punto_aparicion_cama(const Hitbox& zona_cama) const;
    bool es_zona_reservada_cama(const Hitbox& zona) const;
};

#endif
