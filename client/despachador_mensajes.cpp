#include "despachador_mensajes.h"

#include <iostream>

DespachadorMensajes::DespachadorMensajes(Pantalla& pantalla, std::uint32_t id_jugador_local):
    pantalla(pantalla), id_jugador_local(id_jugador_local) {}

void DespachadorMensajes::operator()(const JuegoSnapshot& snapshot) const {
    pantalla.actualizar_jugadores(snapshot.jugadores, id_jugador_local);
    pantalla.actualizar_enemigos(snapshot.enemigos);
    pantalla.actualizar_proyectiles(snapshot.proyectiles);
    pantalla.actualizar_dia(snapshot.dia_actual);
    pantalla.actualizar_animales(snapshot.animales);
}

void DespachadorMensajes::operator()(const AccionRealizadaMensaje& mensaje) const {
    pantalla.registrar_accion(mensaje);
}

void DespachadorMensajes::operator()(const InventarioActualizadoMensaje& mensaje) const {
    pantalla.actualizar_inventario(mensaje.inventario);
}

void DespachadorMensajes::operator()(const ObjetoAgregadoMensaje& mensaje) const {
    pantalla.agregar_objeto(mensaje);
}

void DespachadorMensajes::operator()(const ObjetoActualizadoMensaje& mensaje) const {
    pantalla.actualizar_objeto(mensaje);
}

void DespachadorMensajes::operator()(const ObjetoEliminadoMensaje& mensaje) const {
    pantalla.eliminar_objeto(mensaje.id_objeto);
}

void DespachadorMensajes::operator()(const FinDiaMensaje& mensaje) const {
    pantalla.mostrar_fin_de_dia(mensaje.motivo);
}

void DespachadorMensajes::operator()(const MensajeChat& mensaje) const {
    // Temporal hasta que exista el chat en pantalla
    std::cerr << "[chat] " << mensaje.emisor << ": " << mensaje.texto << '\n';
}
