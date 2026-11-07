#include "sala.h"

#include <memory>
#include <stdexcept>
#include <vector>

#include "common/common_constantes.h"
#include "server/partida/comandos/comandos_juego.h"

Sala::Sala(const std::string& nombre, std::uint8_t max_jugadores):
        nombre(nombre),
        max_jugadores(max_jugadores),
        proximo_id(1),
        cola_comandos(MAX_ACCIONES_PENDIENTES) {}


std::optional<std::uint32_t> Sala::agregar_jugador(const ColaActualizacionPtr& cola) {
    std::uint32_t id = 0;
    {
        std::lock_guard<std::mutex> lock(mtx);
        if (colas_jugadores.size() >= max_jugadores) {
            return std::nullopt;
        }
        id = proximo_id++;
        colas_jugadores.emplace(id, cola);
    }
    // lo dejo fuera del lock porque push puede bloquear si la cola esta llena
    cola_comandos.push(std::make_shared<ComandoCrearJugador>(id));
    return id;
}

void Sala::quitar_jugador(std::uint32_t id) {
    {
        std::lock_guard<std::mutex> lock(mtx);
        const auto it = colas_jugadores.find(id);
        if (it != colas_jugadores.end()) {
            it->second->close();  // despierta al Emisor
            colas_jugadores.erase(it);
        }
    }
    try {
        cola_comandos.push(std::make_shared<ComandoRemoverJugador>(id));
    } catch (const ClosedQueue&) {
        // la partida termino
    }
}

ComandoPtr Sala::crear_comando(const AccionDeJugador& accion) const {
    if (std::holds_alternative<IniciarMovimientoMensaje>(accion.accion)) {
        const auto& inicio = std::get<IniciarMovimientoMensaje>(accion.accion);
        return std::make_shared<ComandoIniciarMovimiento>(accion.id_jugador, inicio.direccion);
    }
    if (std::holds_alternative<DetenerMovimientoMensaje>(accion.accion)) {
        return std::make_shared<ComandoDetenerMovimiento>(accion.id_jugador);
    }
    throw std::invalid_argument("Accion desconocida");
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

void Sala::enviar_a(std::uint32_t id, const MensajeServidor& mensaje) {
    std::lock_guard<std::mutex> lock(mtx);
    enviar_confiable(id, mensaje);
}


void Sala::enviar_a_todos(const MensajeServidor& mensaje) {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<std::uint32_t> ids;  // copia de las claves ids
    for (const auto& entrada: colas_jugadores) {
        ids.push_back(entrada.first);
    }
    for (const std::uint32_t id: ids) {
        enviar_confiable(id, mensaje);
    }
}

// Mensaje que no se puede perder
void Sala::enviar_confiable(std::uint32_t id, const MensajeServidor& mensaje) {
    const auto it = colas_jugadores.find(id);
    if (it == colas_jugadores.end()) {
        return; // el jugador se fue
    }
    if (!it->second->try_push(mensaje)) {
        it->second->close();
        colas_jugadores.erase(it);
    }
}

// si no entra, se descarta a proposito
void Sala::enviar_descartable_a(std::uint32_t id, const MensajeServidor& mensaje) {
    std::lock_guard<std::mutex> lock(mtx);
    const auto it = colas_jugadores.find(id);
    if (it != colas_jugadores.end()) {
        it->second->try_push(mensaje);  
    }
}

void Sala::cerrar() { 
    cola_comandos.close(); 
}

InfoPartida Sala::obtener_info() const {
    std::lock_guard<std::mutex> lock(mtx);
    return InfoPartida{nombre, static_cast<std::uint8_t>(colas_jugadores.size()), max_jugadores};
}
