#ifndef COMMON_OPCODES_PROTOCOLO_H
#define COMMON_OPCODES_PROTOCOLO_H

#include <cstdint>

// ===========================================================================
// Cliente -> Servidor
// ===========================================================================
enum class OpcodeCS : std::uint8_t {

    // Pantalla principal: CrearPartida / UnirsePartida / CargarPartidas.
    // "Crear partida" es en dos pasos: LISTAR_MUNDOS y luego CREAR_PARTIDA.
    // "Cargar partidas" es en dos pasos: LISTAR y luego RETOMAR_PARTIDA.

    // Paso 1 de "Crear partida": pide los mundos disponibles.
    // Un mundo es el conjunto completo: granja + mazmorra  + pueblo.
    // Se envía: LISTAR_MUNDOS |
    // Devuelve: LISTA_MUNDOS
    LISTAR_MUNDOS = 0x01,

    // Paso 2 de "Crear partida": crea la partida y al jugador creador.
    // Se envía: CREAR_PARTIDA | string nombre_partida | string nombre_personaje |
    //           AparienciaDTO apariencia | string mundo (uno de LISTA_MUNDOS)
    // Devuelve: RESPUESTA_LOBBY y, si exito: JUGADOR_CREADO
    CREAR_PARTIDA = 0x02,

    // "Unirse a partida": entra con el código del creador. Crea un jugador NUEVO.
    // Se envía: UNIRSE | string codigo | string nombre_personaje | AparienciaDTO apariencia
    // Devuelve: RESPUESTA_LOBBY y, si exito: JUGADOR_CREADO + un INFO_JUGADOR por cada jugador que ya estaba.
    //           A los que ya estaban: INFO_JUGADOR del nuevo.
    UNIRSE = 0x03,

    // Paso 1 de "Cargar partidas": pide las partidas guardadas.
    // Se envía: LISTAR |
    // Devuelve: LISTA_PARTIDAS
    LISTAR = 0x04,

    // Paso 2 de "Cargar partidas": recupera a un jugador que YA existe.
    // Se envía: RETOMAR_PARTIDA | string nombre_partida
    // Devuelve: RESPUESTA_LOBBY y, si exito: JUGADOR_CREADO + un INFO_JUGADOR
    //           por cada jugador conectado.
    //           A los conectados: INFO_JUGADOR del que volvió.
    RETOMAR_PARTIDA = 0x05,


    // Se envía: INICIAR_MOVIMIENTO | uint8_t direccion
    INICIAR_MOVIMIENTO = 0x10,

    // Se envía: DETENER_MOVIMIENTO |
    DETENER_MOVIMIENTO = 0x11,

    // Usa un objeto del inventario sobre un tile. El servidor decide qué hace
    // (espada ataca, pico pica, pala cava, regadera riega) y si puede.
    // El servidor valida que el tile esté al alcance del jugador. CLICK CON CLICK IZQUIERDO!!
    // Se envía: USAR_HERRAMIENTA | uint8_t casillero_inventario | uint16_t x_tile | uint16_t y_tile
    // Devuelve: si corresponde: INVENTARIO_ACTUALIZACION (recogió algo).
    //           Si no se pudo (sin energía, herramienta incorrecta, tile fuera de
    //           alcance, objetivo invalido): MENSAJE_CHAT tipo ERROR con el motivo que se mostrara en el chat de algun color especifico.
    USAR_HERRAMIENTA = 0x12,

    // Click sobre algo del mundo. CLICK CON CLICK DERECHO!!
    // Se envía: INTERACTUAR | uint16_t x_tile | uint16_t y_tile
    // Devuelve: según el objetivo:
    //           NPC           -> MENSAJE_CHAT tipo NPC (saludo y comandos que entiende)
    //           cultivo listo -> INVENTARIO_ACTUALIZACION
    //           vaca lista    -> INVENTARIO_ACTUALIZACION
    //           cofre         -> INVENTARIO_COFRE
    INTERACTUAR = 0x13,

    // Coloca un objeto del inventario (deco, cofre, semilla).
    // Se envía: COLOCAR_OBJETO | uint8_t casillero_inventario | uint16_t x_tile | uint16_t y_tile
    // Devuelve: INVENTARIO_ACTUALIZACION
    //           Si no se pudo: MENSAJE_CHAT tipo ERROR con el motivo.
    COLOCAR_OBJETO = 0x14,

    // "Ok" al final del día.
    // Se envía: CONFIRMAR_FIN_DIA |
    // Devuelve: ESPERANDO_JUGADORES a todos; cuando están todos: INICIO_DIA
    CONFIRMAR_FIN_DIA = 0x15,

    // Se envía: DEPOSITAR_EN_COFRE | uint32_t id_cofre | uint8_t casillero_inventario |uint8_t cantidad
    // Devuelve: INVENTARIO_COFRE + INVENTARIO_ACTUALIZACION
    DEPOSITAR_EN_COFRE = 0x20,

    // Se envía: RETIRAR_DE_COFRE | uint32_t id_cofre | uint8_t casillero_cofre | uint8_t cantidad
    // Devuelve: INVENTARIO_COFRE + INVENTARIO_ACTUALIZACION
    RETIRAR_DE_COFRE = 0x21,


    // Mensaje a todos los jugadores de la partida.
    // Se envía: CHAT_PUBLICO | string texto
    // Devuelve: MENSAJE_CHAT tipo PUBLICO a todos los conectados
    CHAT_PUBLICO = 0x30,

     // Mensaje privado a un jugador (el cliente interpreta "@user hola").
    // Se envía: CHAT_PRIVADO | string nombre_destinatario | string texto
    // Devuelve: MENSAJE_CHAT tipo PRIVADO al destinatario (y copia al que envió).
    //           Si no existe el destinatario: MENSAJE_CHAT tipo ERROR al que envió.
    CHAT_PRIVADO = 0x31,

    // Se envía: OFRECER_REGALO | uint32_t id_jugador_destino | uint8_t casillero_inventario | uint8_t cantidad_a_regalar
    // Devuelve: REGALO_RECIBIDO al destinatario CLICK CON CLICK DERECHO CUANDO TIENE SELECCIONADO ALGO EN EL INVENTARIO!!
    OFRECER_REGALO = 0x32,

    // Se envía: RESPONDER_REGALO | uint32_t id_jugador_origen | uint8_t aceptar (1/0)
    // Devuelve: RESULTADO_REGALO al que ofreció; si aceptó: INVENTARIO_ACTUALIZACION a los dos
    RESPONDER_REGALO = 0x33,



    // Se envía: DONAR_AL_CENTRO | uint8_t id_set | uint8_t casillero_inventario | uint16_t cantidad
    // Devuelve: CENTRO_COMUNITARIO a todos y INVENTARIO_ACTUALIZACION.
    //           Si se completó el set: SET_COMPLETADO + el premio
    //           (INVENTARIO_ACTUALIZACION si el premio son objetos).
    //           Si se completaron todos: JUEGO_COMPLETADO
    DONAR_AL_CENTRO = 0x40,


    // Botón "Código Multiplayer" en settings.
    // Se envía: PEDIR_CODIGO_MULTIPLAYER |
    // Devuelve: CODIGO_MULTIPLAYER
    PEDIR_CODIGO_MULTIPLAYER = 0x50,


    // El servidor valida que el NPC exista en el mapa del jugador y que esté cerca.
    // Se envía: CONSULTAR_CATALOGO | 
    // Devuelve: CATALOGO_NPC
    CONSULTAR_CATALOGO = 0x60,

    // Se envía: COMPRAR | uint32_t id_npc | uint16_t id_item | uint8_t cantidad
    // Devuelve: INVENTARIO_ACTUALIZACION + MENSAJE_CHAT tipo NPC con el resultado.
    //           Si no se pudo (oro insuficiente, inventario lleno, NPC lejos,
    //           item que ese NPC no vende): MENSAJE_CHAT tipo ERROR con el motivo.
    COMPRAR = 0x61,

    // Se envía: VENDER | uint32_t id_npc | uint8_t casillero_inventario | uint8_t cantidad
    // Devuelve: igual que COMPRAR
    VENDER = 0x62,


    // ---- CHEATS 
};

// ===========================================================================
// Servidor -> Cliente
// ===========================================================================
enum class OpcodeSC : std::uint8_t {

    // Respuesta a cada pedido de lobby.
    // Se envía: RESPUESTA_LOBBY | uint8_t opcode_del_pedido | uint8_t exito |
    //           (si exito en CREAR/UNIRSE/RETOMAR) uint32_t id_jugador
    RESPUESTA_LOBBY = 0x01,

    // Lo que el cliente necesita para construirse al entrar a la partida.
    // Cuándo: tras un CREAR_PARTIDA, UNIRSE o RETOMAR_PARTIDA exitoso.
    // Se envía: JUGADOR_CREADO | uint32_t id_jugador | AparienciaDTO |
    //           MAPA_DATA | datos_mapa |
    //           INVENTARIO_ACTUALIZACION | datos_inventario
    JUGADOR_CREADO = 0x02,

    // Va dentro de JUGADOR_CREADO (y de CAMBIO_MAPA)
    // Se envía: MAPA_DATA | string nombre | uint16_t ancho_tiles | uint16_t alto_tiles |
    //           terreno [ ancho * alto ] | uint16_t cant_objetos [ tipo | x | y ]
    MAPA_DATA = 0x03,

    // Respuesta a LISTAR.
    // Se envía: LISTA_PARTIDAS | uint16_t cant [ string nombre_partida | string nombre_personaje_en esa partida | uint8_t es_multiplayer ]
    LISTA_PARTIDAS = 0x04,

    // Respuesta a LISTAR_MUNDOS.
    // Se envía: LISTA_MUNDOS | uint16_t cant [ string nombre_mundo ]
    LISTA_MUNDOS = 0x05,

    // Respuesta a PEDIR_CODIGO_MULTIPLAYER.
    // Se envía: CODIGO_MULTIPLAYER | string codigo
    CODIGO_MULTIPLAYER = 0x06,

    // Nombre y apariencia de un jugador.
    // Cuándo: alguien entra a la partida (ver UNIRSE y RETOMAR_PARTIDA).
    // Se envía: INFO_JUGADOR | uint32_t id_jugador | string nombre | AparienciaDTO
    INFO_JUGADOR = 0x07,


    // Foto del mundo.
    // Cuándo: cada tick, a todos los jugadores del mapa.
    // Se envía: SNAPSHOT | uint16_t cant_jugadores [ id | x | y | dir | estado | vida | energia | oro ] |
    //           uint16_t cant_enemigos [ id | tipo | x | y | dir | estado ] |
    //           uint16_t cant_items [ id | tipo | x | y ]
   
    SNAPSHOT = 0x10,

    // Inventario propio, solo al dueño.
    // Cuándo: al unirse y cada vez que cambia.
    // Se envía: INVENTARIO_ACTUALIZACION | uint8_t capacidad_maxima |
    //           uint8_t cant_casilleros [ objeto | calidad | cantidad ]
    INVENTARIO_ACTUALIZACION = 0x11,

    // Cuándo: el jugador cruza un portal (granja, pueblo, mazmorra...).
    // Se envía: CAMBIO_MAPA | datos_mapa | uint16_t x | uint16_t y
    CAMBIO_MAPA = 0x12,

    // Contenido de un cofre abierto, solo a quien lo abrió.
    // Cuándo: INTERACTUAR con un cofre, y tras depositar o retirar.
    // Se envía: INVENTARIO_COFRE | uint32_t id_cofre | uint8_t capacidad |
    //           uint8_t cant [ objeto | calidad | cantidad ]
    INVENTARIO_COFRE = 0x13,


    // Cuándo: al empezar cada día.
    // Se envía: INICIO_DIA | uint32_t numero_dia | catálogo del día de Robin
    INICIO_DIA = 0x20,

    // Cuándo: a las 2 am, o cuando todos están inconscientes.
    // Aparece la pantalla de "Ok".
    // Se envía: FIN_DIA | uint8_t motivo (reloj 2am / todos inconscientes)
    FIN_DIA = 0x21,

    // Cuándo: cada vez que alguien da el Ok.
    // Se envía: ESPERANDO_JUGADORES | uint8_t confirmados | uint8_t total
    ESPERANDO_JUGADORES = 0x22,


    // Línea de chat: público, privado, respuesta de NPC o aviso del ERROR
    // (inventario lleno, oro insuficiente, herramienta incorrecta...).
    // Se envía: MENSAJE_CHAT | uint8_t tipo (PUBLICO/PRIVADO/NPC/ERROR) | string emisor |string texto
    MENSAJE_CHAT = 0x30,

    // Cuándo: otro jugador te ofrece un regalo (el cliente muestra aceptar/rechazar).
    // Se envía: REGALO_RECIBIDO | uint32_t id_origen | objeto | calidad | cantidad
    REGALO_RECIBIDO = 0x31,

    // Cuándo: el destinatario respondió tu regalo.
    // Se envía: RESULTADO_REGALO | uint8_t aceptado | uint32_t id_destinatario
    RESULTADO_REGALO = 0x32,


    // Cuándo: un cultivo necesita riego o está listo, o una vaca puede ordeñarse.
    // Se envía: NOTIFICACION | uint8_t tipo | uint32_t id_entidad
    NOTIFICACION = 0x40,

    // Se envia a todos tras cada donacion
    // Se envía: CENTRO_COMUNITARIO | uint8_t cant [ uint8_t id_set | uint8_t completo | uint16_t progreso por item ]
    CENTRO_COMUNITARIO = 0x50,

    // Respuesta a CONSULTAR_CATALOGO 
    // Se envía: CATALOGO_NPC | uint32_t id_npc | uint16_t cant [ uint16_t id_item | string nombre | uint16_t precio ]
    CATALOGO_NPC = 0x51,
    
    // Cuando: se completó un set .
    // Se envía: SET_COMPLETADO | uint8_t id_set
    SET_COMPLETADO = 0x52,

    // Cuándo: se completaron todos los sets.
    // Se envía: JUEGO_COMPLETADO |
    JUEGO_COMPLETADO = 0x53,

};

#endif