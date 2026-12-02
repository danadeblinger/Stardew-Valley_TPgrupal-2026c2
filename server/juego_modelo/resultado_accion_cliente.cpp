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

void ResultadoAccionCliente::envio_mensaje_a(uint32_t id, TipoChat tipo, const std::string& emisor,
                                             const std::string& texto) {
    a_jugador(id, MensajeChat{tipo, emisor, texto});
}

void ResultadoAccionCliente::envio_error_a(uint32_t id, const std::string& texto) {
    envio_mensaje_a(id, TipoChat::ERROR, EMISOR_ERROR, texto);
}

void ResultadoAccionCliente::envio_error_a(uint32_t id, const std::string& emisor,
                                           const std::string& texto) {
    envio_mensaje_a(id, TipoChat::ERROR, emisor, texto);
}

void ResultadoAccionCliente::envio_accion_en_mapa_a(uint32_t id_personaje,
                                                    const std::string& nombre_mapa,
                                                    AccionAnimada accion, Direccion direccion) {
    a_mapa(nombre_mapa, AccionRealizadaMensaje{id_personaje, accion, direccion});
}

const std::vector<EnvioResultado>& ResultadoAccionCliente::get_envios() const { return envios; }

void ResultadoAccionCliente::realizar_guardado_partida() { guardar_partida = true; }

bool ResultadoAccionCliente::partida_debe_guardarse() const { return guardar_partida; }
