#include "resultado_comando.h"

#include <iterator>
#include <utility>

void ResultadoComando::a_jugador(std::uint32_t id, MensajeServidor mensaje) {
    envios.push_back(EnvioMensaje{AJugador{id}, std::move(mensaje)});
}

void ResultadoComando::a_todos(MensajeServidor mensaje) {
    envios.push_back(EnvioMensaje{ATodos{}, std::move(mensaje)});
}

void ResultadoComando::a_mapa(const std::string& nombre_mapa, MensajeServidor mensaje) {
    envios.push_back(EnvioMensaje{AMapa{nombre_mapa}, std::move(mensaje)});
}

const std::vector<EnvioMensaje>& ResultadoComando::get_envios() const { return envios; }