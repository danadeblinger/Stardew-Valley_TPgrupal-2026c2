#include "resultado_accion_cliente.h"

#include <iterator>
#include <utility>

void ResultadoAccionCliente::a_jugador(std::uint32_t id, MensajeServidor mensaje) {
    envios.push_back(EnvioResultado{AJugador{id}, std::move(mensaje)});
}

void ResultadoAccionCliente::a_todos(MensajeServidor mensaje) {
    envios.push_back(EnvioResultado{ATodos{}, std::move(mensaje)});
}

void ResultadoAccionCliente::a_mapa(const std::string& nombre_mapa, MensajeServidor mensaje) {
    envios.push_back(EnvioResultado{AMapa{nombre_mapa}, std::move(mensaje)});
}

const std::vector<EnvioResultado>& ResultadoAccionCliente::get_envios() const { return envios; }

void ResultadoAccionCliente::realizar_guardado_partida(){ guardar_partida = true ;}

bool ResultadoAccionCliente::partida_debe_guardarse() const {return guardar_partida; }