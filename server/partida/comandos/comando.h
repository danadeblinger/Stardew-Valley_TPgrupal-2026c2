#ifndef COMANDO_H
#define COMANDO_H

#include <memory>

#include "server/juego_modelo/resultado_mensaje_cliente.h"

class Juego;

// me baso en el patron Command
class Comando {
public:
    virtual ~Comando() = default;
    virtual ResultadoMensajeCliente ejecutar(Juego& juego) = 0;
};

using ComandoPtr = std::shared_ptr<Comando>;

#endif
