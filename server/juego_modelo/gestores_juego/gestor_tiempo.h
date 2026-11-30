#ifndef GESTOR_TIEMPO_H
#define GESTOR_TIEMPO_H

#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/reloj.h"

class GestorTiempo {
private:
    Reloj reloj;
    std::unordered_set<uint32_t> confirmaron_fin_dia;  // ids jugadores que dieron ok

    bool todos_inconscientes(const std::unordered_map<uint32_t, Jugador>& jugadores) const;
    bool todos_terminaron_el_dia(const std::unordered_map<uint32_t, Jugador>& jugadores) const;
    bool todos_confirmaron(const std::unordered_map<uint32_t, Jugador>& jugadores) const;

public:
    explicit GestorTiempo(uint16_t minutos_por_dia);

    void establecer_dia(uint32_t dia);
    bool esta_detenido() const;

    uint32_t get_dia() const;
    uint8_t get_hora() const;
    uint8_t get_minuto() const;

    // Devuelve true si el día sigue activo y corresponde actualizar el mundo
    bool actualizar(float delta_time);
    void verificar_fin_dia(const std::unordered_map<uint32_t, Jugador>& jugadores,
                                    ResultadoAccionCliente& resultado);

    void dormir(Jugador& jugador, bool en_interior_cabana, ResultadoAccionCliente& resultado);
    bool confirmar_fin_dia(uint32_t id_jugador,
                           const std::unordered_map<uint32_t, Jugador>& jugadores);
    bool al_desconectar_jugador(uint32_t id_jugador,
                                const std::unordered_map<uint32_t, Jugador>& jugadores);
    void empezar_nuevo_dia();

    GestorTiempo(const GestorTiempo&) = delete;
    GestorTiempo& operator=(const GestorTiempo&) = delete;
};

#endif