#include "resultado_mensaje_cliente.h"

#include <iterator>
#include <utility>

void ResultadoMensajeCliente::a_jugador(std::uint32_t id, MensajeServidor mensaje) {
    envios.push_back(EnvioResultado{AJugador{id}, std::move(mensaje)});
}

void ResultadoMensajeCliente::a_todos(MensajeServidor mensaje) {
    envios.push_back(EnvioResultado{ATodos{}, std::move(mensaje)});
}

void ResultadoMensajeCliente::a_mapa(const std::string& nombre_mapa, MensajeServidor mensaje) {
    envios.push_back(EnvioResultado{AMapa{nombre_mapa}, std::move(mensaje)});
}

const std::vector<EnvioResultado>& ResultadoMensajeCliente::get_envios() const { return envios; }