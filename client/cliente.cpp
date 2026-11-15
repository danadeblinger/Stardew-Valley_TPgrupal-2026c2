#include "cliente.h"

#include <QCoreApplication>
#include <chrono>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>
#include <utility>

#include "pantalla_juego.h"
#include "pantalla_titulo.h"

Cliente::Cliente(int argc, char* argv[], const char* hostname, const char* puerto):
        qt_argc(argc),
        sdl(SDL_INIT_VIDEO),
        ventana(),
        renderizador(),
        qt(qt_argc, argv),
        protocolo(Socket(hostname, puerto)),
        pantallaActual(),
        en_ejecucion(true),
        id_jugador(0) {}

void Cliente::procesar_mensajes() {
    if (!pantallaActual) {
        return;
    }
    const DespachadorMensajes despachador(*pantallaActual, id_jugador);
    try {
        MensajeServidor mensaje;
        while (mensajes_recibidos.try_pop(mensaje)) {
            std::visit(despachador, mensaje);
        }
    } catch (const ClosedQueue&) {
        en_ejecucion = false;  // si el servidor se cerró, el cliente también
    }
}

void Cliente::procesar_eventos() {
    SDL_Event evento;
    while (SDL_PollEvent(&evento)) {
        if (es_pedido_de_salida(evento)) {
            en_ejecucion = false;
            return;
        }
        if (pantallaActual) {
            pantallaActual->procesar_evento(evento);
        }
    }
}

void Cliente::ejecutar() {
    try {
        bucle_principal();
    } catch (...) {
        cerrar_conexion();
        throw;
    }
    cerrar_conexion();
}

void Cliente::bucle_principal() {
    cambiar_pantalla(TipoPantalla::TITULO);

    const Duracion delta =
            std::chrono::duration_cast<Duracion>(std::chrono::duration<double>(1.0 / FPS));

    while (en_ejecucion) {
        const RelojSistema::time_point t_inicio = RelojSistema::now();

        procesar_mensajes();

        // Eventos de las ventanas y controles Qt
        QCoreApplication::processEvents();

        // Eventos SDL2pp movimiento, acciones y cierre.
        procesar_eventos();

        if (!en_ejecucion) {
            break;
        }

        if (pantallaActual) {
            const TipoPantalla siguiente = pantallaActual->actualizar();

            for (const AccionCliente& accion: pantallaActual->tomar_acciones()) {
                enviar_accion(accion);
            }

            if (siguiente == TipoPantalla::SALIR) {
                break;
            }

            if (siguiente != TipoPantalla::NINGUNA) {
                cambiar_pantalla(siguiente);
            }

            dibujar_frame();
        }

        const Duracion t_transcurrido = RelojSistema::now() - t_inicio;

        if (t_transcurrido < delta) {
            std::this_thread::sleep_for(delta - t_transcurrido);
        }
    }
}

void Cliente::entrar_a_partida(bool unirse_a_partida) {
    PedidoLobby pedido;
    pedido.nombre_partida = "prueba";

    if (unirse_a_partida) {
        pedido.tipo = OpcodeCS::UNIRSE;
        pedido.nombre_personaje = "B";

        std::cout << "Intentando unirse a la partida: " << pedido.nombre_partida << '\n';
    } else {
        pedido.tipo = OpcodeCS::CREAR_PARTIDA;
        pedido.nombre_personaje = "A";
        pedido.max_jugadores = 4;

        std::cout << "Creando partida: " << pedido.nombre_partida << '\n';
    }

    enviar_pedido(pedido);

    RespuestaLobby respuesta = protocolo.recibir_respuesta_lobby();

    if (!respuesta.exito) {
        if (unirse_a_partida) {
            throw std::runtime_error("No se pudo unir a la partida de prueba");
        }

        throw std::runtime_error("No se pudo crear la partida de prueba");
    }

    std::cout << "Ingreso correcto. ID de jugador: " << respuesta.id_jugador << '\n';

    id_jugador = respuesta.id_jugador;

    std::optional<MensajeServidor> mensaje = protocolo.recibir_mensaje();

    if (!mensaje.has_value()) {
        throw std::runtime_error("No se recibio ningun mensaje del servidor");
    }

    const JugadorCreadoMensaje* jugador_creado =
            std::get_if<JugadorCreadoMensaje>(&mensaje.value());

    if (jugador_creado == nullptr) {
        throw std::runtime_error("El primer mensaje no es JUGADOR_CREADO");
    }

    if (jugador_creado->id_jugador != id_jugador) {
        throw std::runtime_error("El ID del jugador no coincide");
    }

    ventana = std::make_unique<SDL2pp::Window>("Stardew Valley", SDL_WINDOWPOS_UNDEFINED,
                                               SDL_WINDOWPOS_UNDEFINED, ANCHO_VENTANA, ALTO_VENTANA,
                                               SDL_WINDOW_RESIZABLE);

    renderizador = std::make_unique<SDL2pp::Renderer>(*ventana, -1, SDL_RENDERER_SOFTWARE);

    // Se crea la pantalla de juego y se carga su estado inicial
    pantallaActual = std::make_unique<PantallaJuego>(*renderizador);

    pantallaActual->establecer_mapa(jugador_creado->mapa);
    pantallaActual->actualizar_inventario(jugador_creado->inventario);

    // A partir de acá, los mensajes siguientes los recibe el hilo receptor
    receptor = std::make_unique<Receptor>(protocolo, mensajes_recibidos);
    receptor->start();
}

void Cliente::cambiar_pantalla(TipoPantalla tipo) {
    if (tipo == TipoPantalla::NUEVA_PARTIDA || tipo == TipoPantalla::UNIRSE_PARTIDA) {

        entrar_a_partida(tipo == TipoPantalla::UNIRSE_PARTIDA);
        return;
    }

    pantallaActual.reset();

    switch (tipo) {
        case TipoPantalla::TITULO:
            pantallaActual = std::make_unique<PantallaTitulo>();
            break;

        case TipoPantalla::JUEGO:
            if (!renderizador) {
                ventana = std::make_unique<SDL2pp::Window>(
                        "Stardew Valley", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                        ANCHO_VENTANA, ALTO_VENTANA, SDL_WINDOW_RESIZABLE);

                renderizador =
                        std::make_unique<SDL2pp::Renderer>(*ventana, -1, SDL_RENDERER_SOFTWARE);
            }

            pantallaActual = std::make_unique<PantallaJuego>(*renderizador);
            break;

        default:
            break;
    }
}

void Cliente::dibujar_frame() {
    if (!renderizador || dynamic_cast<PantallaJuego*>(pantallaActual.get()) == nullptr) {
        return;
    }

    renderizador->SetDrawColor(SDL2pp::Color(0, 0, 0, 255));
    renderizador->Clear();

    pantallaActual->dibujar();

    renderizador->Present();
}

void Cliente::enviar_pedido(const PedidoLobby& pedido) { protocolo.enviar_pedido(pedido); }

void Cliente::enviar_accion(const AccionCliente& accion) { protocolo.enviar_accion(accion); }

bool Cliente::es_pedido_de_salida(const SDL_Event& evento) const {
    return evento.type == SDL_QUIT ||
           (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_ESCAPE);
}

void Cliente::cerrar_conexion() {
    en_ejecucion = false;
    protocolo.apagar();
    if (receptor) {
        receptor->join();
        receptor.reset();
    }
}
