#ifndef CLIENTE_H
#define CLIENTE_H

#include <QApplication>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <queue>
#include <string>
#include <thread>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>
#include <SDL2pp/SDLTTF.hh>

#include "client/audio/gestor_audio.h"
#include "common/common_queue.h"

#include "emisor.h"
#include "pantalla.h"
#include "protocolo_cliente.h"
#include "receptor.h"
#include "servicio_lobby.h"

class Cliente: public ServicioLobby {
private:
    using RelojSistema = std::chrono::steady_clock;
    using Duracion = RelojSistema::duration;

    int qt_argc;

    const std::string host;
    const std::string servicio;

    SDL2pp::SDL sdl;
    GestorAudio audio;
    SDL2pp::SDLTTF ttf;
    QApplication qt;

    ProtocoloCliente protocolo;

    std::unique_ptr<Pantalla> pantallaActual;

    std::unique_ptr<Queue<MensajeServidor>> mensajes_recibidos;
    std::unique_ptr<Queue<AccionCliente>> acciones_a_enviar;

    std::unique_ptr<Receptor> receptor;
    std::unique_ptr<Emisor> emisor;

    std::atomic<bool> en_ejecucion;
    std::uint32_t id_jugador;

    RespuestaLobby pedir_al_lobby(const PedidoLobby& pedido);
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

    RespuestaLobby crear_partida(const std::string& nombre_partida,
                                 const std::string& nombre_personaje, EstiloPelo estilo_pelo,
                                 std::uint8_t max_jugadores, const std::string& nombre_mundo,
                                 const ColorRopa& ropa = ColorRopa{}) override;

    std::vector<std::string> listar_mundos() override;

    RespuestaLobby unirse(std::uint32_t codigo, const std::string& nombre_personaje,
                          EstiloPelo estilo_pelo, const ColorRopa& ropa = ColorRopa{}) override;

    RespuestaLobby listar_partidas(const std::string& nombre_personaje) override;

    RespuestaLobby retomar_partida(const uint32_t id_partida, const std::string& nombre_partida,
                                   const std::string& nombre_personaje) override;

    void comenzar_partida(const RespuestaLobby& respuesta) override;

    void enviar_pedido(const PedidoLobby& pedido);
    void enviar_accion(const AccionCliente& accion);
};

#endif
