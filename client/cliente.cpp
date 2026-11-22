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
#include "common/common_constantes.h"

Cliente::Cliente(int argc, char* argv[], const char* hostname, const char* puerto):
        qt_argc(argc),
        host(hostname),
        servicio(puerto),
        sdl(SDL_INIT_VIDEO),
        ttf(),
        qt(qt_argc, argv),
        protocolo(Socket(hostname, puerto)),
        pantallaActual(),
        mensajes_recibidos(std::make_unique<Queue<MensajeServidor>>()),
        en_ejecucion(true),
        id_jugador(0) {}

std::queue<MensajeServidor> Cliente::obtener_mensajes() {
    std::queue<MensajeServidor> mensajes;
    try {
        MensajeServidor mensaje;
        while (mensajes_recibidos->try_pop(mensaje)) {
            mensajes.push(std::move(mensaje));
        }
    } catch (const ClosedQueue&) {
        en_ejecucion = false;  // si el servidor se cerró, el cliente también
    }
    return mensajes;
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
            std::chrono::duration_cast<Duracion>(std::chrono::duration<double>(1.0 / FRAMES_POR_SEGUNDO));

    while (en_ejecucion) {
        const RelojSistema::time_point t_inicio = RelojSistema::now();

        // Eventos de las ventanas y controles Qt
        QCoreApplication::processEvents();

        std::queue<MensajeServidor> mensajes = obtener_mensajes();
        if (!en_ejecucion) {
            break;
        }

        const std::vector<AccionCliente> acciones =
            pantallaActual->actualizar(std::move(mensajes));
        for (const AccionCliente& accion: acciones) {
            enviar_accion(accion);
        }

        const TipoPantalla pedido = pantallaActual->pedido_cambio_pantalla();
        if (pedido == TipoPantalla::SALIR) {
            break;
        }

        if (pedido != TipoPantalla::NINGUNA) {
            cambiar_pantalla(pedido);
        } else {
            pantallaActual->dibujar();
        }

        const Duracion t_transcurrido = RelojSistema::now() - t_inicio;
        if (t_transcurrido < delta) {
            std::this_thread::sleep_for(delta - t_transcurrido);
        }
    }
}

void Cliente::entrar_a_partida(bool unirse_a_partida) {
    PedidoLobby pedido;
    pedido.nombre_partida = NOMBRE_PARTIDA_PRUEBA;
    if (unirse_a_partida) {
        pedido.tipo = OpcodeCS::UNIRSE;
        pedido.nombre_personaje = NOMBRE_PERSONAJE_INVITADO;
        std::cout << "Intentando unirse a la partida: " << pedido.nombre_partida << '\n';
    } else {
        pedido.tipo = OpcodeCS::CREAR_PARTIDA;
        pedido.nombre_personaje = NOMBRE_PERSONAJE_CREADOR;
        pedido.max_jugadores = MAX_JUGADORES_PRUEBA;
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

    mensajes_recibidos->push(std::move(mensaje.value()));

    // A partir de acá, los mensajes siguientes los recibe el hilo receptor
    receptor = std::make_unique<Receptor>(protocolo, *mensajes_recibidos);
    receptor->start();
}

void Cliente::cambiar_pantalla(TipoPantalla tipo) {
    if (tipo == TipoPantalla::TITULO && receptor) {
        reconectar();
    }
    if (tipo == TipoPantalla::NUEVA_PARTIDA || tipo == TipoPantalla::UNIRSE_PARTIDA) {
        entrar_a_partida(tipo == TipoPantalla::UNIRSE_PARTIDA);
        tipo = TipoPantalla::JUEGO;
    }

    pantallaActual.reset();

    switch (tipo) {
        case TipoPantalla::TITULO:
            pantallaActual = std::make_unique<PantallaTitulo>();
            break;
        case TipoPantalla::JUEGO:
            pantallaActual = std::make_unique<PantallaJuego>();
            break;
        default:
            break;
    }
}

void Cliente::reconectar() {
    cerrar_conexion();
    protocolo = ProtocoloCliente(Socket(host.c_str(), servicio.c_str()));
    mensajes_recibidos = std::make_unique<Queue<MensajeServidor>>();
    en_ejecucion = true;
}

void Cliente::enviar_pedido(const PedidoLobby& pedido) { protocolo.enviar_pedido(pedido); }

void Cliente::enviar_accion(const AccionCliente& accion) { protocolo.enviar_accion(accion); }

void Cliente::cerrar_conexion() {
    en_ejecucion = false;
    protocolo.apagar();
    if (receptor) {
        receptor->join();
        receptor.reset();
    }
}
