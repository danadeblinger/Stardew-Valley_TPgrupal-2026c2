#ifndef CLIENTE_H
#define CLIENTE_H

#include <chrono>
#include <memory>

#include <SDL2pp/SDL2pp.hh>
#include <SDL2/SDL.h>
#include "protocolo_cliente.h"
#include "pantalla.h"

class Cliente {
private:
    using Reloj = std::chrono::steady_clock;
    using Duracion = Reloj::duration;

    static constexpr double FPS = 60.0;

    SDL2pp::SDL sdl;
    ProtocoloCliente protocolo;

    std::unique_ptr<Pantalla> pantallaActual;
    bool en_ejecucion;
public:
    Cliente(const char* hostname, const char* puerto);
    Cliente(const Cliente&) = delete;
    Cliente& operator=(const Cliente&) = delete;

    void ejecutar();

    void enviar_mensaje(const MensajeCliente& mensaje);
    JuegoSnapshot recibir_snapshot();
};

#endif
