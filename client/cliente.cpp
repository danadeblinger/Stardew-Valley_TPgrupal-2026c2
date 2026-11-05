#include <thread>
#include <chrono>
#include <memory>
#include <stdexcept>

#include "cliente_evento.h"
#include "cliente.h"
#include "pantalla_titulo.h"
#include "pantalla_juego.h"

Cliente::Cliente(const char* hostname, const char* puerto):
    sdl(SDL_INIT_VIDEO),
    protocolo(Socket(hostname, puerto)),
    pantallaActual(),
    en_ejecucion(true)
{}

void Cliente::ejecutar() {

    SDL2pp::Window ventana(
        "Stardew Valley",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        800, 480,
        SDL_WINDOW_RESIZABLE);

    SDL2pp::Renderer sdl_renderer(
        ventana, -1, SDL_RENDERER_SOFTWARE);

    std::cout << "Prueba de movimiento iniciada.\n";
    std::cout << "Mantene W, A, S o D para moverte.\n";
    std::cout << "Solta la tecla para detenerte.\n";
    std::cout << "Presiona Escape para salir.\n" << std::flush;

    this->pantallaActual.reset(new PantallaTitulo(sdl_renderer));
    // Prueba temporal: crear una partida automaticamente.
    PedidoLobby pedido;
    pedido.tipo = OpcodeCliente::CREAR_PARTIDA;
    pedido.nombre_partida = "prueba";
    pedido.max_jugadores = 4;

    this->enviar_pedido(pedido);

    RespuestaLobby respuesta = protocolo.recibir_respuesta_lobby();

    if (!respuesta.exito) {
        throw std::runtime_error("No se pudo crear la partida de prueba");
    }

    std::cout << "Partida creada correctamente. ID de jugador: "<< respuesta.id_jugador << '\n';
    this->pantallaActual.reset(new PantallaJuego(sdl_renderer));
    const Duracion delta =
        std::chrono::duration_cast<Duracion>(std::chrono::duration<double>(SEGUNDOS_POR_FRAME));
    Reloj::time_point t_inicio, t_final;

    while (this->en_ejecucion) {
        t_inicio = Reloj::now();

        SDL_Event evento;

        while (SDL_PollEvent(&evento)) {
            EventoMovimiento resultado = procesar_evento(evento);

            if (resultado.movimiento == Movimiento::SALIR) {
                en_ejecucion = false;
                break;
            }

            if (resultado.movimiento == Movimiento::NINGUNO) {
                continue;
            }

            Direccion direccion;

            switch (resultado.movimiento) {
                case Movimiento::ARRIBA:
                    std::cout << "tecla w presionada" << '\n';
                    direccion = Direccion::ARRIBA;
                    break;

                case Movimiento::ABAJO:
                    std::cout << "tecla s presionada" << '\n';
                    direccion = Direccion::ABAJO;
                    break;

                case Movimiento::IZQUIERDA:
                    std::cout << "tecla a presionada" << '\n';
                    direccion = Direccion::IZQUIERDA;
                    break;

                case Movimiento::DERECHA:
                    std::cout << "tecla d presionada" << '\n';
                    direccion = Direccion::DERECHA;
                    break;

                default:
                    continue;
                }

                if (resultado.tecla_presionada) {
                    this->enviar_accion(IniciarMovimientoMensaje{direccion});
                } else {
                    this->enviar_accion(DetenerMovimientoMensaje{});
                }
        }
        sdl_renderer.Clear();
        this->pantallaActual->dibujar();
        sdl_renderer.Present();

        SDL_Delay(1);


        t_final = Reloj::now();
        Duracion t_transcurrido = t_final - t_inicio;
        if (t_transcurrido < delta) {
            std::chrono::steady_clock::duration t_restante = delta - t_transcurrido;
            std::this_thread::sleep_for(t_restante);
        }
    }
}


void Cliente::enviar_pedido(const PedidoLobby& pedido) {
    protocolo.enviar_pedido(pedido);
}

void Cliente::enviar_accion(const AccionCliente& accion) {
    protocolo.enviar_accion(accion);
}
