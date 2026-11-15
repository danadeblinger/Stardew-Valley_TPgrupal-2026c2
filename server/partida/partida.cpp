#include "partida.h"

Partida::Partida(const std::string& nombre, std::uint8_t max_jugadores,
                 const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos,
                 const ConfiguracionJuego& configuracion):
        sala(nombre, max_jugadores),
        game_loop(sala, gestor_mapas, registro_objetos, configuracion) {}

Sala& Partida::obtener_sala() { return sala; }

InfoPartida Partida::obtener_info() const { return sala.obtener_info(); }

void Partida::iniciar() { game_loop.start(); }

void Partida::detener() {
    game_loop.stop();
    game_loop.join();
}
