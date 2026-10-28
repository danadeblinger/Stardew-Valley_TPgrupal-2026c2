#include "sala.h"

#include "common/common_constantes.h"

Sala::Sala(const std::string& nombre, std::uint8_t max_jugadores):
        nombre(nombre),
        max_jugadores(max_jugadores),
        proximo_id(1),
        cola_acciones(MAX_ACCIONES_PENDIENTES) {}


std::optional<std::uint32_t> Sala::agregar_jugador(const ColaActualizacionPtr& cola) {
    std::lock_guard<std::mutex> lock(mtx);
    if (colas_jugadores.size() >= max_jugadores) {
        return std::nullopt;
    }
    const std::uint32_t id = proximo_id++;
    colas_jugadores.emplace(id, cola);
    return id;
}

void Sala::quitar_jugador(std::uint32_t id) {
    std::lock_guard<std::mutex> lock(mtx);
    colas_jugadores.erase(id);
}

void Sala::encolar_accion(const AccionDeJugador& accion) {
    cola_acciones.try_push(accion); 
}

std::optional<AccionDeJugador> Sala::sacar_accion() {
    AccionDeJugador accion;
    if (!cola_acciones.try_pop(accion)) {
        return std::nullopt;
    }
    return accion;
}

void Sala::publicar_snapshot(const JuegoSnapshot& snapshot) {
    std::lock_guard<std::mutex> lock(mtx);
    for (auto& entrada: colas_jugadores) {
        try {
            entrada.second->try_push(snapshot);
        } catch (const ClosedQueue&) {

        }
    }
}

InfoPartida Sala::obtener_info() const {
    std::lock_guard<std::mutex> lock(mtx);
    return InfoPartida{nombre, static_cast<std::uint8_t>(colas_jugadores.size()), max_jugadores};
}