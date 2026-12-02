#include "partida.h"

#include <utility>

Partida::Partida(std::uint32_t id, const std::string& nombre, const std::string& duenio,
                 std::uint8_t max_jugadores, const GestorMapas& gestor_mapas,
                 const RegistroObjetos& registro_objetos, const ConfiguracionJuego& configuracion,
                 std::optional<DataPartida> data_partida_guardada,
                 const GestorPersistencia& gestor_persistencia):
        sala(id, nombre, duenio, max_jugadores),
        game_loop(sala, gestor_mapas, registro_objetos, configuracion,
                  std::move(data_partida_guardada), gestor_persistencia) {}


Sala& Partida::obtener_sala() { return sala; }

InfoPartida Partida::obtener_info() const { return sala.obtener_info(); }

void Partida::iniciar() { game_loop.start(); }

void Partida::detener() {
    game_loop.stop();
    game_loop.join();
}
