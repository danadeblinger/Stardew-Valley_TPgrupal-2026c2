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

    // Se envia: JUGADOR_CREADO | id_jugador | MAPA_DATA | datos del mapa |
    // INVENTARIO_ACTUALIZACION | datos_inventario
    //Ver en protocolo servidor
    JUGADOR_CREADO = 0x02,
    
    MAPA_DATA= 0x03,
 
    // Juego
    // SNAPSHOT | cant_jugadores [ id | x | y ]*cant_jugadores
    SNAPSHOT = 0x10,

    // INVENTARIO |  capacidad_maxima | cant_casilleros [ objeto |  calidad |  cantidad ] 
    // Solo se envia al dueño: al unirse y cada vez que su inventario cambia
    INVENTARIO_ACTUALIZACION = 0x11,
};
 
#endif
