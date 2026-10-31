#ifndef RESULTADO_COMANDO_H
#define RESULTADO_COMANDO_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/common_mensajes.h"
#include "envio_mensaje.h"

class ResultadoComando {
private:
    std::vector<EnvioMensaje> envios;

public:
    void a_jugador(std::uint32_t id, MensajeServidor mensaje);
    void a_todos(MensajeServidor mensaje);
    void a_mapa(const std::string& nombre_mapa, MensajeServidor mensaje);

    const std::vector<EnvioMensaje>& get_envios() const;
};

#endif