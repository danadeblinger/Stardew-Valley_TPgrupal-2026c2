#include "cliente.h"

#include <chrono>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>
#include <utility>

#include "cliente_evento.h"
#include "pantalla_juego.h"
#include "pantalla_titulo.h"

Cliente::Cliente(const char* hostname, const char* puerto):
        sdl(SDL_INIT_VIDEO),
        protocolo(Socket(hostname, puerto)),
        pantallaActual(),
        en_ejecucion(true),
        id_jugador(0) {}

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
        if (const JuegoSnapshot* snapshot = std::get_if<JuegoSnapshot>(&mensaje)) {
            pantallaActual->actualizar_jugadores(snapshot->jugadores, this->id_jugador);
            pantallaActual->actualizar_enemigos(snapshot->enemigos);
            pantallaActual->actualizar_proyectiles(snapshot->proyectiles);
        } else if (const AccionRealizadaMensaje* accion = std::get_if<AccionRealizadaMensaje>(&mensaje)) {
            pantallaActual->registrar_accion(*accion);
        } else if (const MensajeChat* chat = std::get_if<MensajeChat>(&mensaje)) {
            // temporal hasta que exista el chat
            std::cerr << "[chat] " << chat->emisor << ": " << chat->texto << '\n';
        }
    }
}

void Cliente::ejecutar(bool unirse_a_partida) {

    SDL2pp::Window ventana("Stardew Valley", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 768,
                           512, SDL_WINDOW_RESIZABLE);

    SDL2pp::Renderer sdl_renderer(ventana, -1, SDL_RENDERER_SOFTWARE);

    std::cout << "Prueba de movimiento iniciada.\n";
    std::cout << "Mantene W, A, S o D para moverte.\n";
    std::cout << "Solta la tecla para detenerte.\n";
    std::cout << "Presiona Escape para salir.\n" << std::flush;

    this->pantallaActual.reset(new PantallaTitulo(sdl_renderer));
    // Configurar el pedido de lobby
    PedidoLobby pedido;

    pedido.nombre_partida = "prueba";

    if (unirse_a_partida) {
        // El segundo cliente se une a la partida existente
        pedido.tipo = OpcodeCS::UNIRSE;
        pedido.nombre_personaje = "B";
        std::cout << "Intentando unirse a la partida: " << pedido.nombre_partida << '\n';

    } else {
        // El primer cliente crea la partida
        pedido.tipo = OpcodeCS::CREAR_PARTIDA;
        pedido.nombre_personaje = "A";
        pedido.max_jugadores = 4;
        std::cout << "Creando partida: " << pedido.nombre_partida << '\n';
    }

    // Enviar pedido al servidor
    this->enviar_pedido(pedido);

    // Recibir respuesta del lobby
    RespuestaLobby respuesta = protocolo.recibir_respuesta_lobby();

    if (!respuesta.exito) {

        if (unirse_a_partida) {
            throw std::runtime_error("No se pudo unir a la partida de prueba");
        }

        throw std::runtime_error("No se pudo crear la partida de prueba");
    }

    std::cout << "Ingreso correcto. ID de jugador: " << respuesta.id_jugador << '\n';
    this->id_jugador = respuesta.id_jugador;
    std::optional<MensajeServidor> mensaje = protocolo.recibir_mensaje();

    if (!mensaje.has_value()) {
        throw std::runtime_error("No se recibio ningun mensaje del servidor");
    }

    const JugadorCreadoMensaje* jugador_creado =
            std::get_if<JugadorCreadoMensaje>(&mensaje.value());

    if (jugador_creado == nullptr) {
        throw std::runtime_error("El primer mensaje no es JUGADOR_CREADO");
    }

    if (jugador_creado->id_jugador != this->id_jugador) {
        throw std::runtime_error("El ID del jugador no coincide");
    }

    this->pantallaActual.reset(new PantallaJuego(sdl_renderer));
    this->pantallaActual->establecer_mapa(jugador_creado->mapa);

    PantallaJuego* pantalla_juego = static_cast<PantallaJuego*>(this->pantallaActual.get());
    pantalla_juego->actualizar_inventario(jugador_creado->inventario);

    hilo_receptor = std::thread(&Cliente::recibir_mensajes, this);

    const Duracion delta =
            std::chrono::duration_cast<Duracion>(std::chrono::duration<double>(SEGUNDOS_POR_FRAME));
    Reloj::time_point t_inicio, t_final;

    while (this->en_ejecucion) {
        t_inicio = Reloj::now();
        this->procesar_mensajes();

        SDL_Event evento;
        
        while (SDL_PollEvent(&evento)) {
            const EventoMovimiento resultado = procesar_evento(evento);
            if (resultado.movimiento == Movimiento::SALIR) {
                en_ejecucion = false;
                break;
            }
            if (const std::optional<AccionCliente> accion = teclas.traducir(evento)) {
                this->enviar_accion(*accion);
            }
            if (const std::optional<AccionCliente> accion = traductor.traducir(evento)) {
                this->enviar_accion(*accion);

            if (resultado.slot_seleccionado != -1) {
                PantallaJuego* pantalla_juego = dynamic_cast<PantallaJuego*>(pantallaActual.get());
                if (pantalla_juego != nullptr) {
                    pantalla_juego->seleccionar_slot(resultado.slot_seleccionado);
                }
            }
            if (resultado.movimiento == Movimiento::NINGUNO) {
                continue;
            }
        }

        this->pantallaActual->actualizar();
        sdl_renderer.SetDrawColor(SDL2pp::Color(0, 0, 0, 255));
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
    en_ejecucion = false;
    protocolo.apagar();
    hilo_receptor.join();
}


void Cliente::enviar_pedido(const PedidoLobby& pedido) { protocolo.enviar_pedido(pedido); }

void Cliente::enviar_accion(const AccionCliente& accion) { protocolo.enviar_accion(accion); }
