#ifndef CLIENTE_H
#define CLIENTE_H

#include <chrono>
#include <memory>

#include <SDL2pp/SDL2pp.hh>
#include <SDL2/SDL.h>
#include <cstdint>
#include <thread>
#include <mutex>
#include <queue>
#include <atomic>

#include "protocolo_cliente.h"
#include "pantalla.h"
#include "client/entrada/teclas_movimiento.h"
#include "client/entrada/traductor_click.h"

class Cliente {
private:
    using Reloj = std::chrono::steady_clock;
    using Duracion = Reloj::duration;
    
    static constexpr double FPS = 60.0;
    static constexpr int ANCHO_VENTANA = 768;
    static constexpr int ALTO_VENTANA = 512;

    SDL2pp::SDL sdl;
    SDL2pp::Window ventana;
    SDL2pp::Renderer renderizador;
    ProtocoloCliente protocolo;

    std::unique_ptr<Pantalla> pantallaActual;
    std::queue<MensajeServidor> mensajes_recibidos;
    std::mutex mutex_mensajes;
    std::thread hilo_receptor;
    std::atomic<bool> en_ejecucion;
    std::uint32_t id_jugador;

    TeclasMovimiento teclas;
    TraductorClick traductor;

    void recibir_mensajes();
    void procesar_mensajes();
    void procesar_eventos();
    void dibujar_frame();
    std::queue<MensajeServidor> obtener_mensajes();

    bool es_pedido_de_salida(const SDL_Event& evento) const;

public:
    Cliente(const char* hostname, const char* puerto);
    Cliente(const Cliente&) = delete;
    Cliente& operator=(const Cliente&) = delete;

    void ejecutar(bool unirse_a_partida = false);

    void enviar_pedido(const PedidoLobby&);
    void enviar_accion(const AccionCliente&);
};

#endif
