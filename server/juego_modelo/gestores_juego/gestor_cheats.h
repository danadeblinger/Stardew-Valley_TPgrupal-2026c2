#ifndef GESTOR_CHEATS_H
#define GESTOR_CHEATS_H

#include <cstdint>
#include <string>
#include <unordered_map>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/gestores/gestor_mundos.h"
#include "server/juego_modelo/resultado_accion_cliente.h"

#include "gestor_centro_comunitario.h"
#include "gestor_tiempo.h"

class GestorCheats {
private:
    GestorMundos& gestor_mundos;
    GestorCentroComunitario& gestor_centro;
    GestorTiempo& gestor_tiempo;

    void responder(const Jugador& jugador, TipoChat tipo, const std::string& texto,
                   ResultadoAccionCliente& resultado) const;
    void modificar_recurso(Jugador& jugador, const CheatMensaje& cheat,
                           ResultadoAccionCliente& resultado);
    bool completar(Jugador& jugador, ObjetivoCheat objetivo,
                   std::unordered_map<uint32_t, Jugador>& jugadores,
                   ResultadoAccionCliente& resultado);
    void pasar_de_nivel(Jugador& jugador, ResultadoAccionCliente& resultado);
    void cuidar(Jugador& jugador, ObjetivoCheat objetivo, ResultadoAccionCliente& resultado);
    void completar_set(const Jugador& jugador, IdSet id_set,
                       std::unordered_map<uint32_t, Jugador>& jugadores,
                       ResultadoAccionCliente& resultado);
    void completar_todos(const Jugador& jugador, std::unordered_map<uint32_t, Jugador>& jugadores,
                         ResultadoAccionCliente& resultado);
    void completar_dia(const Jugador& jugador, std::unordered_map<uint32_t, Jugador>& jugadores,
                       ResultadoAccionCliente& resultado);

public:
    GestorCheats(GestorMundos& gestor_mundos, GestorCentroComunitario& gestor_centro,
                 GestorTiempo& gestor_tiempo);

    // Devuelve true si el cheat inicio un nuevo dia
    bool aplicar(Jugador& jugador, const CheatMensaje& cheat,
                 std::unordered_map<uint32_t, Jugador>& jugadores,
                 ResultadoAccionCliente& resultado);


    GestorCheats(const GestorCheats&) = delete;
    GestorCheats& operator=(const GestorCheats&) = delete;
};

#endif
