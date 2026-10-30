#ifndef COMMON_OPCODES_PROTOCOLO_H
#define COMMON_OPCODES_PROTOCOLO_H
 
#include <cstdint>
 
// ---------------------------------------------------------------------------
// Cliente -> Servidor
// ---------------------------------------------------------------------------
enum class OpcodeCliente : std::uint8_t {
    // Lobby
    CREAR_PARTIDA = 0x01,  // CREAR_PARTIDA | string nombre_partida | max_jugadores
    UNIRSE = 0x02,         // UNIRSE | string nombre_partida
    LISTAR = 0x03,         // LISTAR |
 
    // Juego
    INICIAR_MOVIMIENTO = 0x10,  // INICIAR_MOVIMIENTO | direccion
    DETENER_MOVIMIENTO = 0x11,  // DETENER_MOVIMIENTO | 
};
 
// ---------------------------------------------------------------------------
// Servidor -> Cliente
// ---------------------------------------------------------------------------
enum class OpcodeServidor : std::uint8_t {
    // Lobby: una respuesta por cada pedido
    // RESPUESTA_LOBBY | opcode_del_pedido | exito | payload segun el pedido
    //   CREAR_PARTIDA / UNIRSE, exito=1 : u32 id_jugador
    //   CREAR_PARTIDA / UNIRSE, exito=0 : (sin payload)

    RESPUESTA_LOBBY = 0x01,
 
    MAPA_DATA= 0x02,
 
    // Juego
    // SNAPSHOT | cant_jugadores [ id | x | y ]*cant_jugadores
    SNAPSHOT = 0x10,

    // INVENTARIO | cant_casilleros [ tipo_objeto | cantidad ]*cant_casilleros
    // Solo se envia al dueño: al unirse y cada vez que su inventario cambia
    INVENTARIO = 0x11,
};
 
#endif