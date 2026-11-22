#ifndef CLIENTE_H
#define CLIENTE_H

#include <queue>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <thread>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>
#include <SDL2pp/SDLTTF.hh>
#include <QApplication>

#include "common/common_queue.h"

#include "pantalla.h"
#include "protocolo_cliente.h"
#include "receptor.h"

class Cliente {
private:
    using RelojSistema = std::chrono::steady_clock;
    using Duracion = RelojSistema::duration;

    int qt_argc;

    const std::string host;
    const std::string servicio;

    SDL2pp::SDL sdl;
    SDL2pp::SDLTTF ttf;
    QApplication qt;

    ProtocoloCliente protocolo;

    std::unique_ptr<Pantalla> pantallaActual;

    std::unique_ptr<Queue<MensajeServidor>> mensajes_recibidos;
    std::unique_ptr<Receptor> receptor;

    std::atomic<bool> en_ejecucion;
    std::uint32_t id_jugador;

    void entrar_a_partida(bool unirse_a_partida);
    void cambiar_pantalla(TipoPantalla tipo);
    std::queue<MensajeServidor> obtener_mensajes();

    void cerrar_conexion();
    void bucle_principal();

    void reconectar();

public:
    Cliente(int argc, char* argv[], const char* hostname, const char* puerto);

    Cliente(const Cliente&) = delete;
    Cliente& operator=(const Cliente&) = delete;

    void ejecutar();

    void enviar_pedido(const PedidoLobby& pedido);
    void enviar_accion(const AccionCliente& accion);
};

#endif
