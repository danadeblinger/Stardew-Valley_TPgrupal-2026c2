#include "cliente.h"

#include <chrono>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>
#include <utility>

#include <QCoreApplication>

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
    mensajes_recibidos(),
    mutex_mensajes(),
    hilo_receptor(),
    en_ejecucion(true),
    id_jugador(0),
    teclas(),
    traductor() {}

void Cliente::recibir_mensajes() {
    while (en_ejecucion) {
        try {
            std::optional<MensajeServidor> mensaje = protocolo.recibir_mensaje();

            if (mensaje.has_value()) {
                std::lock_guard<std::mutex> lock(mutex_mensajes);
                mensajes_recibidos.push(std::move(mensaje.value()));
            } else {
                en_ejecucion = false;
                break;
            }
        } catch (const std::exception& e) {
            std::cerr << "Receptor: " << e.what() << '\n';
            en_ejecucion = false;
            break;
        }
    }
}

std::queue<MensajeServidor> Cliente::obtener_mensajes() {
    std::lock_guard<std::mutex> lock(mutex_mensajes);

    std::queue<MensajeServidor> mensajes;
    std::swap(mensajes, mensajes_recibidos);

    return mensajes;
}

void Cliente::procesar_mensajes() {
    std::queue<MensajeServidor> mensajes = obtener_mensajes();

    while (!mensajes.empty()) {
        MensajeServidor mensaje = std::move(mensajes.front());
        mensajes.pop();

        if (const MensajeChat* chat = std::get_if<MensajeChat>(&mensaje)) {
            // Temporal hasta que exista el chat.
            std::cerr << "[chat] " << chat->emisor << ": "
                      << chat->texto << '\n';
            continue;
        }

        PantallaJuego* juego = dynamic_cast<PantallaJuego*>(pantallaActual.get());

        if (juego == nullptr) {
            continue;
        }

        if (const JuegoSnapshot* snapshot = std::get_if<JuegoSnapshot>(&mensaje)) {
            juego->actualizar_jugadores(snapshot->jugadores, id_jugador);
            juego->actualizar_enemigos(snapshot->enemigos);
            juego->actualizar_proyectiles(snapshot->proyectiles);
            juego->actualizar_dia(snapshot->dia_actual);

        } else if (const AccionRealizadaMensaje* accion =
                       std::get_if<AccionRealizadaMensaje>(&mensaje)) {
            juego->registrar_accion(*accion);

        } else if (const InventarioActualizadoMensaje* inventario =
                       std::get_if<InventarioActualizadoMensaje>(&mensaje)) {
            juego->actualizar_inventario(inventario->inventario);

        } else if (const ObjetoAgregadoMensaje* agregado =
                       std::get_if<ObjetoAgregadoMensaje>(&mensaje)) {
            juego->agregar_objeto(*agregado);

        } else if (const ObjetoEliminadoMensaje* eliminado =
                       std::get_if<ObjetoEliminadoMensaje>(&mensaje)) {
            juego->eliminar_objeto(eliminado->id_objeto);

        } else if (const FinDiaMensaje* fin =
                       std::get_if<FinDiaMensaje>(&mensaje)) {
            juego->mostrar_fin_de_dia(fin->motivo);

        } else if (const ObjetoActualizadoMensaje* actualizado =
                       std::get_if<ObjetoActualizadoMensaje>(&mensaje)) {
            juego->actualizar_objeto(*actualizado);
        }
    }
}

void Cliente::entrar_a_partida(bool unirse_a_partida) {
    PedidoLobby pedido;
    pedido.nombre_partida = "prueba";

    if (unirse_a_partida) {
        pedido.tipo = OpcodeCS::UNIRSE;
        pedido.nombre_personaje = "B";

        std::cout << "Intentando unirse a la partida: "
            << pedido.nombre_partida << '\n';
    } else {
        pedido.tipo = OpcodeCS::CREAR_PARTIDA;
        pedido.nombre_personaje = "A";
        pedido.max_jugadores = 4;

        std::cout << "Creando partida: "
            << pedido.nombre_partida << '\n';
    }

    enviar_pedido(pedido);

    RespuestaLobby respuesta = protocolo.recibir_respuesta_lobby();

    if (!respuesta.exito) {
        if (unirse_a_partida) {
            throw std::runtime_error("No se pudo unir a la partida de prueba");
        }

        throw std::runtime_error("No se pudo crear la partida de prueba");
    }

    std::cout << "Ingreso correcto. ID de jugador: "
        << respuesta.id_jugador << '\n';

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

    ventana = std::make_unique<SDL2pp::Window>(
        "Stardew Valley",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        ANCHO_VENTANA,
        ALTO_VENTANA,
        SDL_WINDOW_RESIZABLE
    );

    renderizador = std::make_unique<SDL2pp::Renderer>(
        *ventana,
        -1,
        SDL_RENDERER_SOFTWARE
    );

    // Se crea la pantalla de juego y se carga su estado inicial
    pantallaActual = std::make_unique<PantallaJuego>(*renderizador);

    pantallaActual->establecer_mapa(jugador_creado->mapa);
    pantallaActual->actualizar_inventario(jugador_creado->inventario);

    // A partir de acá, los mensajes siguientes los recibe el hilo receptor
    hilo_receptor = std::thread(&Cliente::recibir_mensajes, this);
}

void Cliente::cambiar_pantalla(TipoPantalla tipo) {
    if (tipo == TipoPantalla::NUEVA_PARTIDA ||
        tipo == TipoPantalla::UNIRSE_PARTIDA) {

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
                    "Stardew Valley",
                    SDL_WINDOWPOS_UNDEFINED,
                    SDL_WINDOWPOS_UNDEFINED,
                    ANCHO_VENTANA,
                    ALTO_VENTANA,
                    SDL_WINDOW_RESIZABLE
                );

                renderizador = std::make_unique<SDL2pp::Renderer>(
                    *ventana,
                    -1,
                    SDL_RENDERER_SOFTWARE
                );
            }

            pantallaActual = std::make_unique<PantallaJuego>(*renderizador);
            break;

        default:
            break;
    }
}

void Cliente::ejecutar() {
    cambiar_pantalla(TipoPantalla::TITULO);

    const Duracion delta =
        std::chrono::duration_cast<Duracion>(
            std::chrono::duration<double>(1.0 / FPS));

    while (en_ejecucion) {
        const Reloj::time_point t_inicio = Reloj::now();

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

            for (const AccionCliente& accion : pantallaActual->tomar_acciones()) {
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

        const Duracion t_transcurrido = Reloj::now() - t_inicio;

        if (t_transcurrido < delta) {
            std::this_thread::sleep_for(delta - t_transcurrido);
        }
    }

    en_ejecucion = false;

    protocolo.apagar();

    if (hilo_receptor.joinable()) {
        hilo_receptor.join();
    }
}

void Cliente::procesar_eventos() {
    SDL_Event evento;

    while (SDL_PollEvent(&evento)) {
        if (es_pedido_de_salida(evento)) {
            en_ejecucion = false;
            return;
        }

        PantallaJuego* juego = dynamic_cast<PantallaJuego*>(pantallaActual.get());

        // Los eventos de juego no se procesan mientras estamos en el menú Qt
        if (juego == nullptr) {
            continue;
        }

        const SDL2pp::Point camara = juego->get_camara();

        if (const std::optional<AccionCliente> accion = teclas.traducir(evento)) {
            enviar_accion(*accion);
        }

        if (const std::optional<AccionCliente> accion =
                traductor.traducir(evento, camara)) {
            enviar_accion(*accion);
        }

        if (evento.type == SDL_KEYDOWN &&
            evento.key.keysym.sym == SDLK_RETURN &&
            juego->esta_en_fin_de_dia()) {
            enviar_accion(ConfirmarFinDiaMensaje{});
        }

        juego->seleccionar_slot(traductor.get_casillero());
    }
}

void Cliente::dibujar_frame() {
    if (!renderizador ||
        dynamic_cast<PantallaJuego*>(pantallaActual.get()) == nullptr) {
        return;
    }

    renderizador->SetDrawColor(SDL2pp::Color(0, 0, 0, 255));
    renderizador->Clear();

    pantallaActual->dibujar();

    renderizador->Present();
}

void Cliente::enviar_pedido(const PedidoLobby& pedido) {
    protocolo.enviar_pedido(pedido);
}

void Cliente::enviar_accion(const AccionCliente& accion) {
    protocolo.enviar_accion(accion);
}

bool Cliente::es_pedido_de_salida(const SDL_Event& evento) const {
    return evento.type == SDL_QUIT ||
        (evento.type == SDL_KEYDOWN &&
         evento.key.keysym.sym == SDLK_ESCAPE);
}
