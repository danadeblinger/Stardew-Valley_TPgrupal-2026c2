#include "comandos_juego.h"

#include "server/juego_modelo/juego.h"

ComandoCrearJugador::ComandoCrearJugador(uint32_t id_jugador, const std::string& nombre_personaje):
        id_jugador(id_jugador), nombre_personaje(nombre_personaje) {}

ResultadoAccionCliente ComandoCrearJugador::ejecutar(Juego& juego) {
    return juego.crear_jugador(id_jugador, nombre_personaje);
}

ComandoRemoverJugador::ComandoRemoverJugador(uint32_t id_jugador): id_jugador(id_jugador) {}

ResultadoAccionCliente ComandoRemoverJugador::ejecutar(Juego& juego) {
    juego.remover_jugador(id_jugador);
    return {};
}

ComandoIniciarMovimiento::ComandoIniciarMovimiento(uint32_t id_jugador, Direccion direccion):
        id_jugador(id_jugador), direccion(direccion) {}

ResultadoAccionCliente ComandoIniciarMovimiento::ejecutar(Juego& juego) {
    juego.iniciar_movimiento_jugador(id_jugador, direccion);
    return {};
}

ComandoDetenerMovimiento::ComandoDetenerMovimiento(uint32_t id_jugador):
        id_jugador(id_jugador) {}

ResultadoAccionCliente ComandoDetenerMovimiento::ejecutar(Juego& juego) {
    juego.detener_movimiento_jugador(id_jugador);
    return {};
}

ComandoChatPublico::ComandoChatPublico(uint32_t id_jugador, const std::string& texto):
        id_jugador(id_jugador), texto(texto) {}

ResultadoAccionCliente ComandoChatPublico::ejecutar(Juego& juego) {
    return juego.chat_publico(id_jugador, texto);
}

ComandoChatPrivado::ComandoChatPrivado(uint32_t id_jugador, const std::string& destinatario,
                                       const std::string& texto):
        id_jugador(id_jugador), destinatario(destinatario), texto(texto) {}

ResultadoAccionCliente ComandoChatPrivado::ejecutar(Juego& juego) {
    return juego.chat_privado(id_jugador, destinatario, texto);
}

ComandoOfrecerRegalo::ComandoOfrecerRegalo(uint32_t id_jugador, uint32_t id_destinatario, uint8_t casillero, uint8_t cantidad): 
    id_jugador(id_jugador),
    id_destinatario(id_destinatario),
    casillero(casillero),
    cantidad(cantidad) {}

ResultadoAccionCliente ComandoOfrecerRegalo::ejecutar(Juego& juego) {
    return juego.ofrecer_regalo(id_jugador, id_destinatario, casillero, cantidad);
}

ComandoResponderRegalo::ComandoResponderRegalo(uint32_t id_jugador, uint32_t id_emisor, bool es_aceptado):
        id_jugador(id_jugador), id_emisor_del_regalo(id_emisor), es_aceptado(es_aceptado) {}

ResultadoAccionCliente ComandoResponderRegalo::ejecutar(Juego& juego) {
    return juego.responder_regalo(id_jugador, id_emisor_del_regalo, es_aceptado);
}

ComandoInteractuar::ComandoInteractuar(uint32_t id_jugador, uint16_t x_tile, uint16_t y_tile):
        id_jugador(id_jugador), x_tile(x_tile), y_tile(y_tile) {}

ResultadoAccionCliente ComandoInteractuar::ejecutar(Juego& juego) {
    return juego.interactuar(id_jugador, x_tile, y_tile);
}

/*
ComandoConsultarCatalogo::ComandoConsultarCatalogo(uint32_t id_jugador):
        id_jugador(id_jugador) {}

ResultadoAccionCliente ComandoConsultarCatalogo::ejecutar(Juego& juego) {
    return juego.consultar_catalogo(id_jugador);
}

ComandoComprar::ComandoComprar(uint32_t id_jugador, TipoObjeto obj, uint8_t cantidad):
        id_jugador(id_jugador), obj(obj), cantidad(cantidad) {}

ResultadoAccionCliente ComandoComprar::ejecutar(Juego& juego) {
    return juego.comprar_a_npc(id_jugador, obj, cantidad);
}

ComandoVender::ComandoVender(uint32_t id_jugador, TipoObjeto obj, uint8_t cantidad):
        id_jugador(id_jugador), obj(obj), cantidad(cantidad) {}

ResultadoAccionCliente ComandoVender::ejecutar(Juego& juego) {
    return juego.vender_a_npc(id_jugador, obj, cantidad);
}

*/