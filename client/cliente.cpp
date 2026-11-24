#include "cliente.h"

#include <QCoreApplication>
#include <QInputDialog>
#include <QLineEdit>
#include <QString>
#include <chrono>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>
#include <utility>

#include "pantalla_juego.h"
#include "client/pantallas/pantalla_titulo.h"
#include "client/pantallas/pantalla_crear_partida.h"
#include "client/pantallas/pantalla_unirse_a_partida.h"
#include "common/common_constantes.h"

Cliente::Cliente(int argc, char* argv[], const char* hostname, const char* puerto):
        qt_argc(argc),
        host(hostname),
        servicio(puerto),
        sdl(SDL_INIT_VIDEO | SDL_INIT_AUDIO),
        ttf(),
        qt(qt_argc, argv),
        protocolo(Socket(hostname, puerto)),
        pantallaActual(),
        mensajes_recibidos(std::make_unique<Queue<MensajeServidor>>()),
        acciones_a_enviar(std::make_unique<Queue<AccionCliente>>()),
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

        std::queue<MensajeServidor> mensajes = obtener_mensajes();
        if (!en_ejecucion) {
            break;
        }

        const std::vector<AccionCliente> acciones =
            pantallaActual->actualizar(std::move(mensajes));
        for (const AccionCliente& accion: acciones) {
            enviar_accion(accion);
        }

        // Eventos de las ventanas y controles Qt
        QCoreApplication::processEvents();
        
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

RespuestaLobby Cliente::pedir_al_lobby(const PedidoLobby& pedido) {
    protocolo.enviar_pedido(pedido);
    return protocolo.recibir_respuesta_lobby();
}
RespuestaLobby Cliente::crear_partida(const std::string& nombre_partida,
    const std::string& nombre_personaje, std::uint8_t max_jugadores) {
    
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::CREAR_PARTIDA;
    pedido.nombre_partida = nombre_partida;
    pedido.nombre_personaje = nombre_personaje;
    pedido.max_jugadores = max_jugadores;
    return pedir_al_lobby(pedido);
}

RespuestaLobby Cliente::unirse(std::uint32_t codigo, const std::string& nombre_personaje) {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::UNIRSE;
    pedido.codigo = codigo;
    pedido.nombre_personaje = nombre_personaje;
    return pedir_al_lobby(pedido);
}

RespuestaLobby Cliente::listar_partidas(const std::string& nombre_personaje) {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::LISTAR;
    pedido.nombre_personaje = nombre_personaje;
    return pedir_al_lobby(pedido);
}

RespuestaLobby Cliente::retomar_partida(const std::string& nombre_partida, const std::string& nombre_personaje) {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::RETOMAR_PARTIDA;
    pedido.nombre_partida = nombre_partida;
    pedido.nombre_personaje = nombre_personaje;
    return pedir_al_lobby(pedido);
}

void Cliente::comenzar_partida(const RespuestaLobby& respuesta) {

    if (!respuesta.exito) {
        throw std::invalid_argument(MSG_COMENZAR_SIN_EXITO);
    }

    id_jugador = respuesta.id_jugador;

    std::optional<MensajeServidor> mensaje = protocolo.recibir_mensaje();

    if (!mensaje.has_value()) {
        throw std::runtime_error("No se recibio ningun mensaje del servidor");
    }

    const JugadorCreadoMensaje* jugador_creado = std::get_if<JugadorCreadoMensaje>(&mensaje.value());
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

    // y las acciones del jugador las manda el hilo emisor
    emisor = std::make_unique<Emisor>(protocolo, *acciones_a_enviar);
    emisor->start();
}

// Para test hasta que aparezca en pantalla para ingresar bien con los textos
void Cliente::entrar_a_partida(bool unirse_a_partida) {
    RespuestaLobby respuesta;
    if (unirse_a_partida) {
        respuesta = unirse(pedir_codigo_de_prueba(), NOMBRE_PERSONAJE_INVITADO);
    } else {
        respuesta = crear_partida(NOMBRE_PARTIDA_PRUEBA, NOMBRE_PERSONAJE_CREADOR, MAX_JUGADORES_PRUEBA);
    }
    if (!respuesta.exito) {
        throw std::runtime_error(unirse_a_partida ? MSG_ERROR_UNIRSE_PARTIDA : MSG_ERROR_CREAR_PARTIDA);
    }
    comenzar_partida(respuesta);
}

// Hasta que no este el lobby pongo un cuadrodo para escribir el codigo
std::uint32_t Cliente::pedir_codigo_de_prueba() const {
    bool acepto = false;
    const QString texto = QInputDialog::getText(nullptr, TITULO_DIALOGO_CODIGO,
        ETIQUETA_DIALOGO_CODIGO, QLineEdit::Normal, QString(), &acepto);
    bool es_numero = false;
    const std::uint32_t codigo = texto.toUInt(&es_numero);
    if (!acepto || !es_numero) {
        throw std::runtime_error(MSG_CODIGO_INVALIDO);
    }
    return codigo;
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
            pantallaActual = std::make_unique<PantallaTitulo>(*this);
            break;
        case TipoPantalla::JUEGO:
            pantallaActual = std::make_unique<PantallaJuego>();
            break;
        case TipoPantalla::CREAR_PARTIDA:
            pantallaActual = std::make_unique<PantallaCrearPartida>(*this);
            break;
        case TipoPantalla::UNIRSE_A_PARTIDA:
            pantallaActual = std::make_unique<PantallaUnirseAPartida>(*this);
            break;
        default:
            break;
    }
}

void Cliente::reconectar() {
    cerrar_conexion();
    protocolo = ProtocoloCliente(Socket(host.c_str(), servicio.c_str()));
    mensajes_recibidos = std::make_unique<Queue<MensajeServidor>>();
    acciones_a_enviar = std::make_unique<Queue<AccionCliente>>();
    en_ejecucion = true;
}

void Cliente::enviar_pedido(const PedidoLobby& pedido) { protocolo.enviar_pedido(pedido); }

void Cliente::enviar_accion(const AccionCliente& accion) { acciones_a_enviar->push(accion); }

void Cliente::cerrar_conexion() {
    en_ejecucion = false;
    acciones_a_enviar->close();  // despierta al emisor si esta esperando en pop
    protocolo.apagar(); // despierta al emisor/receptor si estan bloqueados en el socket
    if (emisor) {
        emisor->join();
        emisor.reset();
    }
    if (receptor) {
        receptor->join();
        receptor.reset();
    }
}
