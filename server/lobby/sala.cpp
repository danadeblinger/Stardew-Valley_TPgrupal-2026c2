#include "sala.h"

#include <memory>
#include <stdexcept>

#include "common/common_constantes.h"
#include "server/partida/comandos_juego.h"

Sala::Sala(const std::string& nombre, std::uint8_t max_jugadores):
        nombre(nombre),
        max_jugadores(max_jugadores),
        proximo_id(1),
        cola_comandos(MAX_ACCIONES_PENDIENTES) {}


std::optional<std::uint32_t> Sala::agregar_jugador(const ColaActualizacionPtr& cola) {
    std::uint32_t id = 0;
    std::lock_guard<std::mutex> lock(mtx);
    if (colas_jugadores.size() >= max_jugadores) {
        return std::nullopt;
    }
    id = proximo_id++;
    colas_jugadores.emplace(id, cola);
    cola_comandos.push(std::make_shared<ComandoCrearJugador>(id));
    return id;
}

void Sala::quitar_jugador(std::uint32_t id) {
    std::lock_guard<std::mutex> lock(mtx);
    colas_jugadores.erase(id);
    try {
        cola_comandos.push(std::make_shared<ComandoRemoverJugador>(id));
    } catch (const ClosedQueue&) {
        // la partida termino
    }
}

ComandoPtr Sala::crear_comando(const AccionDeJugador& accion) const {
    switch (accion.accion.tipo) {
        case COMENZAR_MOVIMIENTO:
            return std::make_shared<ComandoIniciarMovimiento>(accion.id_jugador,
                accion.accion.direccion);
        case DETENER_MOVIMIENTO:
            return std::make_shared<ComandoDetenerMovimiento>(accion.id_jugador);
        default:
            throw std::invalid_argument("Accion desconocida");
    }
}

void Sala::encolar_accion(const AccionDeJugador& accion) {
    cola_comandos.push(crear_comando(accion));
}

std::optional<ComandoPtr> Sala::sacar_comando() {
    ComandoPtr comando;
    if (!cola_comandos.try_pop(comando)) {
        return std::nullopt;
    }
    return comando;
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

//Se manda el inventario modificado solo al id especificado
bool Sala::publicar_inventario(std::uint32_t id, const InventarioDTO& inventario) {
    std::lock_guard<std::mutex> lock(mtx);
    const auto it = colas_jugadores.find(id);
    if (it == colas_jugadores.end()) {
        return true;  // el jugador ya se fue
    }
    try {
        return it->second->try_push(inventario);
    } catch (const ClosedQueue&) {
        return true;
    }
}

void Sala::cerrar() { 
    cola_comandos.close(); 
}

InfoPartida Sala::obtener_info() const {
    std::lock_guard<std::mutex> lock(mtx);
    return InfoPartida{nombre, static_cast<std::uint8_t>(colas_jugadores.size()), max_jugadores};
}
