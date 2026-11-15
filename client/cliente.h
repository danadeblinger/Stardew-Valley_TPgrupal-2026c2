#ifndef CLIENTE_H
#define CLIENTE_H

#include <QApplication>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <thread>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "common/common_queue.h"

#include "despachador_mensajes.h"
#include "pantalla.h"
#include "protocolo_cliente.h"
#include "receptor.h"

class Cliente {
private:
    using RelojSistema = std::chrono::steady_clock;
    using Duracion = RelojSistema::duration;

    static constexpr double FPS = 60.0;
    static constexpr int ANCHO_VENTANA = 768;
    static constexpr int ALTO_VENTANA = 512;

    int qt_argc;

    SDL2pp::SDL sdl;
    std::unique_ptr<SDL2pp::Window> ventana;
    std::unique_ptr<SDL2pp::Renderer> renderizador;

    QApplication qt;

    ProtocoloCliente protocolo;

    std::unique_ptr<Pantalla> pantallaActual;

    Queue<MensajeServidor> mensajes_recibidos;
    std::unique_ptr<Receptor> receptor;

    std::atomic<bool> en_ejecucion;
    std::uint32_t id_jugador;

    void entrar_a_partida(bool unirse_a_partida);
    void cambiar_pantalla(TipoPantalla tipo);

    void procesar_mensajes();
    void procesar_eventos();
    void dibujar_frame();
    void cerrar_conexion();
    void bucle_principal();

    bool es_pedido_de_salida(const SDL_Event& evento) const;

public:
    Cliente(int argc, char* argv[], const char* hostname, const char* puerto);

    Cliente(const Cliente&) = delete;
    Cliente& operator=(const Cliente&) = delete;

    void ejecutar();

    void enviar_pedido(const PedidoLobby& pedido);
    void enviar_accion(const AccionCliente& accion);
};

#endif
