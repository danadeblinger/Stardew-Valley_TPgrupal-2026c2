#ifndef SERVICIO_LOBBY_H
#define SERVICIO_LOBBY_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_mensajes.h"

// Lo que una pantalla necesita para hablar con el lobby del server
class ServicioLobby {
public:
    virtual RespuestaLobby crear_partida(const std::string& nombre_partida,
                                         const std::string& nombre_personaje,
                                         EstiloPelo estilo_pelo, std::uint8_t max_jugadores,
                                         const std::string& nombre_mundo,
                                         const ColorRopa& ropa = ColorRopa{}) = 0;

    // Nombres de los mundos con los que se puede crear una partida
    virtual std::vector<std::string> listar_mundos() = 0;

    virtual RespuestaLobby unirse(std::uint32_t codigo, const std::string& nombre_personaje,
                                  EstiloPelo estilo_pelo, const ColorRopa& ropa = ColorRopa{}) = 0;

    virtual RespuestaLobby listar_partidas(const std::string& nombre_personaje) = 0;

    virtual RespuestaLobby retomar_partida(const uint32_t id_partida,
                                           const std::string& nombre_partida,
                                           const std::string& nombre_personaje) = 0;

    virtual void comenzar_partida(const RespuestaLobby& respuesta) = 0;

    virtual ~ServicioLobby() = default;
};

#endif
