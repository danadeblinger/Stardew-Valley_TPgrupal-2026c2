#ifndef ENVIO_MENSAJE_H
#define ENVIO_MENSAJE_H

#include <cstdint>
#include <string>
#include <variant>

#include "common/common_mensajes.h"

struct AJugador { std::uint32_t id; };
struct ATodos {};
struct AMapa { std::string nombre; };

using Destino = std::variant<AJugador, ATodos, AMapa>;

struct EnvioMensaje {
    Destino destino;
    MensajeServidor mensaje;
};

#endif