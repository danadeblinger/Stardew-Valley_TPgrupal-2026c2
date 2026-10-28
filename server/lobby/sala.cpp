#include "sala.h"

#include "common/common_constantes.h"

Sala::Sala(const std::string& nombre, std::uint8_t max_jugadores):
        nombre(nombre),
        max_jugadores(max_jugadores),
        jugadores_actuales(0),
        proximo_id(1),
        cola_acciones(MAX_ACCIONES_PENDIENTES) {}

std::optional<std::uint32_t> Sala::agregar_jugador() {
    std::lock_guard<std::mutex> lock(mtx);
    if (jugadores_actuales >= max_jugadores) {
        return std::nullopt;
    }
    ++jugadores_actuales;
    return proximo_id++;
}

void Sala::quitar_jugador() {
    std::lock_guard<std::mutex> lock(mtx);
    if (jugadores_actuales > 0) {
        --jugadores_actuales;
    }
}

void Sala::encolar_accion(const AccionDeJugador& accion) { cola_acciones.try_push(accion); }

InfoPartida Sala::obtener_info() const {
    std::lock_guard<std::mutex> lock(mtx);
    return InfoPartida{nombre, jugadores_actuales, max_jugadores};
}
