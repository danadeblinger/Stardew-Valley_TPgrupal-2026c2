#include "cliente.h"

#include <chrono>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>
#include <utility>

#include "pantalla_juego.h"
#include "pantalla_titulo.h"

Cliente::Cliente(const char* hostname, const char* puerto):
    sdl(SDL_INIT_VIDEO),
    ventana("Stardew Valley", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, ANCHO_VENTANA,
        ALTO_VENTANA, SDL_WINDOW_RESIZABLE),
    renderizador(ventana, -1, SDL_RENDERER_SOFTWARE),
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
            pantallaActual->actualizar_dia(snapshot->dia_actual);
        } else if (const AccionRealizadaMensaje* accion = std::get_if<AccionRealizadaMensaje>(&mensaje)) {
            pantallaActual->registrar_accion(*accion);
        } else if (const InventarioActualizadoMensaje* inventario =
                std::get_if<InventarioActualizadoMensaje>(&mensaje)) {
            pantallaActual->actualizar_inventario(inventario->inventario);
        } else if (const MensajeChat* chat = std::get_if<MensajeChat>(&mensaje)) {
            // temporal hasta que exista el chat
            std::cerr << "[chat] " << chat->emisor << ": " << chat->texto << '\n';
        } else if (const ObjetoAgregadoMensaje* agregado = std::get_if<ObjetoAgregadoMensaje>(&mensaje)) {
            pantallaActual->agregar_objeto(*agregado);
        } else if (const ObjetoEliminadoMensaje* eliminado = std::get_if<ObjetoEliminadoMensaje>(&mensaje)) {
            pantallaActual->eliminar_objeto(eliminado->id_objeto);
        } else if (const FinDiaMensaje* fin = std::get_if<FinDiaMensaje>(&mensaje)) {
            pantallaActual->mostrar_fin_de_dia(fin->motivo);
        } else if (const ObjetoActualizadoMensaje* actualizado =
                    std::get_if<ObjetoActualizadoMensaje>(&mensaje)) {
            pantallaActual->actualizar_objeto(*actualizado);
        } 
    }
}

void Cliente::ejecutar(bool unirse_a_partida) {

    std::cout << "Prueba de movimiento iniciada.\n";
    std::cout << "Mantene W, A, S o D para moverte.\n";
    std::cout << "Solta la tecla para detenerte.\n";
    std::cout << "Presiona Escape para salir.\n" << std::flush;

    this->pantallaActual = std::make_unique<PantallaTitulo>(renderizador);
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

    this->pantallaActual = std::make_unique<PantallaJuego>(renderizador);
    this->pantallaActual->establecer_mapa(jugador_creado->mapa);
    this->pantallaActual->actualizar_inventario(jugador_creado->inventario);

    hilo_receptor = std::thread(&Cliente::recibir_mensajes, this);

    const Duracion delta =
        std::chrono::duration_cast<Duracion>(std::chrono::duration<double>(SEGUNDOS_POR_FRAME));

    while (this->en_ejecucion) {
        const Reloj::time_point t_inicio = Reloj::now();

        this->procesar_mensajes();
        this->procesar_eventos();
        this->pantallaActual->actualizar();
        this->dibujar_frame();

        const Duracion t_transcurrido = Reloj::now() - t_inicio;
        if (t_transcurrido < delta) {
            std::this_thread::sleep_for(delta - t_transcurrido);
        }
    }
    en_ejecucion = false;
    protocolo.apagar();
    hilo_receptor.join();
}

void Cliente::procesar_eventos() {
    SDL_Event evento;
    while (SDL_PollEvent(&evento)) {
        if (es_pedido_de_salida(evento)) {
            en_ejecucion = false;
            return;
        }

        const SDL2pp::Point camara = pantallaActual->get_camara();

        if (const std::optional<AccionCliente> accion = teclas.traducir(evento)) {
            enviar_accion(*accion);
        }

        if (const std::optional<AccionCliente> accion = traductor.traducir(evento, camara)) {
            enviar_accion(*accion);
        }

        if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_RETURN &&
            pantallaActual->esta_en_fin_de_dia()) {
            enviar_accion(ConfirmarFinDiaMensaje{});
        }

        pantallaActual->seleccionar_slot(traductor.get_casillero());
    }
}

void Cliente::dibujar_frame() {
    renderizador.SetDrawColor(SDL2pp::Color(0, 0, 0, 255));
    renderizador.Clear();
    this->pantallaActual->dibujar();
    renderizador.Present();
}


void Cliente::enviar_pedido(const PedidoLobby& pedido) { protocolo.enviar_pedido(pedido); }

void Cliente::enviar_accion(const AccionCliente& accion) { protocolo.enviar_accion(accion); }

bool Cliente::es_pedido_de_salida(const SDL_Event& evento) const {
    return evento.type == SDL_QUIT ||
        (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_ESCAPE);
}
