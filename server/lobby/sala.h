#ifndef SALA_H
#define SALA_H

#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>

#include "common/common_dtos.h"
#include "common/common_mensajes.h"
#include "common/common_queue.h"
#include "server/partida/comandos/comando.h"

#include "accion_de_jugador.h"
#include "cola_actualizacion.h"

class Sala {
private:
    uint32_t id;
    const std::string duenio;
    const std::string nombre;
    const std::uint8_t max_jugadores;
    mutable std::mutex mtx;
    std::uint32_t proximo_id;
    std::optional<std::uint32_t> codigo;
    std::map<std::uint32_t, ColaActualizacionPtr> colas_jugadores;
    Queue<ComandoPtr> cola_comandos;

    ComandoPtr crear_comando(const AccionDeJugador& accion) const;

    void enviar_confiable(std::uint32_t id, const MensajeServidor& mensaje);  // requiere mtx tomado

public:
    Sala(std::uint32_t id, const std::string& nombre, const std::string& duenio,std::uint8_t max_jugadores);

    std::optional<std::uint32_t> agregar_jugador(const std::string& nombre_personaje,
                                                 const ColaActualizacionPtr& cola);

    void quitar_jugador(std::uint32_t id);

    void encolar_accion(const AccionDeJugador& accion);

    std::optional<ComandoPtr> sacar_comando();

    void enviar_a(std::uint32_t id, const MensajeServidor& mensaje);

    void enviar_a_todos(const MensajeServidor& mensaje);

    void enviar_descartable_a(std::uint32_t id, const MensajeServidor& mensaje);

    void cerrar();

    void establecer_codigo(std::uint32_t codigo);

    std::optional<std::uint32_t> obtener_codigo() const;

    InfoPartida obtener_info() const;
};


#endif
