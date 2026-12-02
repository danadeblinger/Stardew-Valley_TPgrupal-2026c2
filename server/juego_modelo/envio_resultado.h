#ifndef ENVIO_RESULTADO_H
#define ENVIO_RESULTADO_H

#include <cstdint>
#include <string>
#include <variant>

#include "common/common_mensajes.h"

struct AJugador {
    std::uint32_t id;
};
struct ATodos {};
struct AMapa {
    std::string nombre;
};

using Destino = std::variant<AJugador, ATodos, AMapa>;

struct EnvioResultado {
    Destino destino;
    MensajeServidor mensaje;
};

#endif
