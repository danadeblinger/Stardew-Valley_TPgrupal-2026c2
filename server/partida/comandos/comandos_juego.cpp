#include "comandos_juego.h"

#include "server/juego_modelo/juego.h"

ComandoCrearJugador::ComandoCrearJugador(std::uint32_t id_jugador, const std::string& nombre_personaje):
        id_jugador(id_jugador), nombre_personaje(nombre_personaje) {}

ResultadoMensajeCliente ComandoCrearJugador::ejecutar(Juego& juego) {
    return juego.crear_jugador(id_jugador, nombre_personaje);
}
ComandoRemoverJugador::ComandoRemoverJugador(std::uint32_t id_jugador): id_jugador(id_jugador) {}

ResultadoMensajeCliente ComandoRemoverJugador::ejecutar(Juego& juego) {
    juego.remover_jugador(id_jugador);
    return {};
}

ComandoIniciarMovimiento::ComandoIniciarMovimiento(std::uint32_t id_jugador, Direccion direccion):
        id_jugador(id_jugador), direccion(direccion) {}

ResultadoMensajeCliente ComandoIniciarMovimiento::ejecutar(Juego& juego) {
    juego.iniciar_movimiento_jugador(id_jugador, direccion);
    return {};
}

ComandoDetenerMovimiento::ComandoDetenerMovimiento(std::uint32_t id_jugador):
    id_jugador(id_jugador) {}

ResultadoMensajeCliente ComandoDetenerMovimiento::ejecutar(Juego& juego) {
    juego.detener_movimiento_jugador(id_jugador);
    return {};
}

ComandoChatPublico::ComandoChatPublico(std::uint32_t id_jugador, const std::string& texto):
        id_jugador(id_jugador), texto(texto) {}

ResultadoMensajeCliente ComandoChatPublico::ejecutar(Juego& juego) {
    return juego.chat_publico(id_jugador, texto);
}

ComandoChatPrivado::ComandoChatPrivado(std::uint32_t id_jugador, const std::string& destinatario,
                                       const std::string& texto):
        id_jugador(id_jugador), destinatario(destinatario), texto(texto) {}

ResultadoMensajeCliente ComandoChatPrivado::ejecutar(Juego& juego) {
    return juego.chat_privado(id_jugador, destinatario, texto);
}

ComandoOfrecerRegalo::ComandoOfrecerRegalo(std::uint32_t id_jugador,
                                           std::uint32_t id_destinatario, std::uint8_t casillero, uint8_t cantidad):
        id_jugador(id_jugador), id_destinatario(id_destinatario), casillero(casillero), cantidad(cantidad) {}

ResultadoMensajeCliente ComandoOfrecerRegalo::ejecutar(Juego& juego) {
    return juego.ofrecer_regalo(id_jugador, id_destinatario, casillero, cantidad);
}

ComandoResponderRegalo::ComandoResponderRegalo(std::uint32_t id_jugador,
                                               std::uint32_t id_emisor, bool aceptar):
        id_jugador(id_jugador), id_emisor_del_regalo(id_emisor), aceptar(aceptar) {}

ResultadoMensajeCliente ComandoResponderRegalo::ejecutar(Juego& juego) {
    return juego.responder_regalo(id_jugador, id_emisor_del_regalo, aceptar);
}