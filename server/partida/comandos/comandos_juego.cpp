#include "comandos_juego.h"

#include "server/juego_modelo/juego.h"

ComandoCrearJugador::ComandoCrearJugador(uint32_t id_jugador, const std::string& nombre_personaje,
                                         EstiloPelo estilo_pelo, const ColorRopa& ropa):
        id_jugador(id_jugador),
        nombre_personaje(nombre_personaje),
        estilo_pelo(estilo_pelo),
        ropa(ropa) {}

ResultadoAccionCliente ComandoCrearJugador::ejecutar(Juego& juego) {
    return juego.crear_jugador(id_jugador, nombre_personaje, estilo_pelo, ropa);
}

ComandoRemoverJugador::ComandoRemoverJugador(uint32_t id_jugador): id_jugador(id_jugador) {}

ResultadoAccionCliente ComandoRemoverJugador::ejecutar(Juego& juego) {
    return juego.remover_jugador(id_jugador);
}

ComandoIniciarMovimiento::ComandoIniciarMovimiento(uint32_t id_jugador, Direccion direccion):
        id_jugador(id_jugador), direccion(direccion) {}

ResultadoAccionCliente ComandoIniciarMovimiento::ejecutar(Juego& juego) {
    juego.iniciar_movimiento_jugador(id_jugador, direccion);
    return {};
}

ComandoDetenerMovimiento::ComandoDetenerMovimiento(uint32_t id_jugador): id_jugador(id_jugador) {}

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

ComandoOfrecerRegalo::ComandoOfrecerRegalo(uint32_t id_jugador, uint32_t id_destinatario,
                                           uint8_t casillero, uint8_t cantidad):
        id_jugador(id_jugador),
        id_destinatario(id_destinatario),
        casillero(casillero),
        cantidad(cantidad) {}

ResultadoAccionCliente ComandoOfrecerRegalo::ejecutar(Juego& juego) {
    return juego.ofrecer_regalo(id_jugador, id_destinatario, casillero, cantidad);
}

ComandoResponderRegalo::ComandoResponderRegalo(uint32_t id_jugador, uint32_t id_emisor,
                                               bool es_aceptado):
        id_jugador(id_jugador), id_emisor_del_regalo(id_emisor), es_aceptado(es_aceptado) {}

ResultadoAccionCliente ComandoResponderRegalo::ejecutar(Juego& juego) {
    return juego.responder_regalo(id_jugador, id_emisor_del_regalo, es_aceptado);
}

ComandoInteractuar::ComandoInteractuar(uint32_t id_jugador, uint16_t x_tile, uint16_t y_tile):
        id_jugador(id_jugador), x_tile(x_tile), y_tile(y_tile) {}

ResultadoAccionCliente ComandoInteractuar::ejecutar(Juego& juego) {
    return juego.interactuar(id_jugador, x_tile, y_tile);
}
ComandoDepositarEnCofre::ComandoDepositarEnCofre(uint32_t id_jugador, uint32_t id_cofre,
                                                 uint8_t casillero, uint8_t cantidad):
        id_jugador(id_jugador), id_cofre(id_cofre), casillero(casillero), cantidad(cantidad) {}

ResultadoAccionCliente ComandoDepositarEnCofre::ejecutar(Juego& juego) {
    return juego.depositar_en_cofre(id_jugador, id_cofre, casillero, cantidad);
}

ComandoRetirarDeCofre::ComandoRetirarDeCofre(uint32_t id_jugador, uint32_t id_cofre,
                                             uint8_t casillero, uint8_t cantidad):
        id_jugador(id_jugador), id_cofre(id_cofre), casillero(casillero), cantidad(cantidad) {}

ResultadoAccionCliente ComandoRetirarDeCofre::ejecutar(Juego& juego) {
    return juego.retirar_de_cofre(id_jugador, id_cofre, casillero, cantidad);
}

ComandoUsarObjeto::ComandoUsarObjeto(uint32_t id_jugador, uint8_t casillero, uint16_t x_tile,
                                     uint16_t y_tile):
        id_jugador(id_jugador), casillero(casillero), x_tile(x_tile), y_tile(y_tile) {}

ResultadoAccionCliente ComandoUsarObjeto::ejecutar(Juego& juego) {
    return juego.usar_objeto(id_jugador, casillero, x_tile, y_tile);
}

ComandoIniciarDefensa::ComandoIniciarDefensa(uint32_t id_jugador, uint8_t casillero):
        id_jugador(id_jugador), casillero(casillero) {}

ResultadoAccionCliente ComandoIniciarDefensa::ejecutar(Juego& juego) {
    return juego.iniciar_defensa_jugador(id_jugador, casillero);
}

ComandoDetenerDefensa::ComandoDetenerDefensa(uint32_t id_jugador): id_jugador(id_jugador) {}

ResultadoAccionCliente ComandoDetenerDefensa::ejecutar(Juego& juego) {
    return juego.detener_defensa_jugador(id_jugador);
}

ComandoConfirmarFinDia::ComandoConfirmarFinDia(uint32_t id_jugador): id_jugador(id_jugador) {}
ResultadoAccionCliente ComandoConfirmarFinDia::ejecutar(Juego& juego) {
    return juego.confirmar_fin_dia(id_jugador);
}

ComandoConsultarCatalogo::ComandoConsultarCatalogo(uint32_t id_jugador): id_jugador(id_jugador) {}
ResultadoAccionCliente ComandoConsultarCatalogo::ejecutar(Juego& juego) {
    return juego.consultar_catalogo(id_jugador);
}

ComandoComprar::ComandoComprar(uint32_t id_jugador, const std::string& item, uint8_t cantidad):
        id_jugador(id_jugador), item(item), cantidad(cantidad) {}
ResultadoAccionCliente ComandoComprar::ejecutar(Juego& juego) {
    return juego.comprar_a_npc(id_jugador, item, cantidad);
}

ComandoVender::ComandoVender(uint32_t id_jugador, const std::string& item, uint8_t cantidad):
        id_jugador(id_jugador), item(item), cantidad(cantidad) {}
ResultadoAccionCliente ComandoVender::ejecutar(Juego& juego) {
    return juego.vender_a_npc(id_jugador, item, cantidad);
}

ComandoCheat::ComandoCheat(uint32_t id_jugador, const CheatMensaje& cheat):
        id_jugador(id_jugador), cheat(cheat) {}

ResultadoAccionCliente ComandoCheat::ejecutar(Juego& juego) {
    return juego.aplicar_cheat(id_jugador, cheat);
}

ComandoAgregarASet::ComandoAgregarASet(uint32_t id_jugador, const std::string& item,
                                       uint16_t cantidad):
        id_jugador(id_jugador), item(item), cantidad(cantidad) {}

ResultadoAccionCliente ComandoAgregarASet::ejecutar(Juego& juego) {
    return juego.agregar_a_set(id_jugador, item, cantidad);
}

ComandoConsultarSet::ComandoConsultarSet(uint32_t id_jugador): id_jugador(id_jugador) {}

ResultadoAccionCliente ComandoConsultarSet::ejecutar(Juego& juego) {
    return juego.consultar_set(id_jugador);
}

ComandoDormir::ComandoDormir(uint32_t id_jugador): id_jugador(id_jugador) {}

ResultadoAccionCliente ComandoDormir::ejecutar(Juego& juego) { return juego.dormir(id_jugador); }
