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
    // Devuelve: RESPUESTA_LOBBY y, si exito: JUGADOR_CREADO + un INFO_JUGADOR por cada jugador que
    // ya estaba.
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

    // Usa un objeto del inventario sobre un tile. CLICK IZQUIERDO.
    // El servidor decide qué hace según el objeto: herramienta (espada ataca, pico pica,
    // pala cava, regadera riega), colocable (deco, cofre) o semilla (se planta).
    // Valida que el tile esté al alcance del jugador.
    // Se envía: USAR_OBJETO | uint8_t casillero_inventario | uint16_t x_tile | uint16_t y_tile
    // Devuelve: si corresponde: INVENTARIO_ACTUALIZACION.
    //           Si no se pudo (sin energía, tile fuera de alcance, objetivo inválido):
    //           MENSAJE_CHAT tipo ERROR con el motivo.
    USAR_OBJETO = 0x12,

    // Click sobre algo del mundo. CLICK CON CLICK DERECHO!!
    // Se envía: INTERACTUAR | uint16_t x_tile | uint16_t y_tile
    // Devuelve: según el objetivo:
    //           NPC           -> MENSAJE_CHAT tipo NPC (saludo y comandos que entiende)
    //           cultivo listo -> INVENTARIO_ACTUALIZACION
    //           vaca lista    -> INVENTARIO_ACTUALIZACION
    //           cofre         -> INVENTARIO_COFRE
    INTERACTUAR = 0x13,

    // El jugador comienza a defenderse
    // Se envia: INICIAR_DEFENSA | uint8_t casillero
    INICIAR_DEFENSA = 0x14,

    // El jugador deja de defenderse
    DETENER_DEFENSA = 0x16,

    // "Ok" al final del día.
    // Se envía: CONFIRMAR_FIN_DIA |
    // Devuelve: ESPERANDO_JUGADORES a todos; cuando están todos: INICIO_DIA
    CONFIRMAR_FIN_DIA = 0x15,

    // El jugador acepta irse a dormir en su cama.
    // Se envía: DORMIR |
    DORMIR = 0x17,

    // Se envía: DEPOSITAR_EN_COFRE | uint32_t id_cofre | uint8_t casillero_inventario |uint8_t
    // cantidad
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

    // Se envía: OFRECER_REGALO | uint32_t id_jugador_destino | uint8_t casillero_inventario |
    // uint8_t cantidad_a_regalar
    // Devuelve: REGALO_RECIBIDO al destinatario CLICK CON CLICK DERECHO CUANDO TIENE SELECCIONADO
    // ALGO EN EL INVENTARIO!!
    OFRECER_REGALO = 0x32,

    // Se envía: RESPONDER_REGALO | uint32_t id_jugador_origen | uint8_t aceptar (1/0)
    // Devuelve: RESULTADO_REGALO al que ofreció; si aceptó: INVENTARIO_ACTUALIZACION a los dos
    RESPONDER_REGALO = 0x33,


    // Dona objetos de un casillero a un set (cultivos, metales o animales).
    // El servidor valida: jugador cerca del centro, set no completado, el objeto sirve
    // para ese set (en cultivos, calidad INCREIBLE o PERFECTA) y que aún falte de ese objeto.
    // Si cantidad > faltante, se toma solo lo que falta.
    // Se envía: DONAR_AL_CENTRO | uint8_t id_set | uint8_t casillero_inventario | uint8_t cantidad
    // Devuelve: CENTRO_COMUNITARIO a todos + INVENTARIO_ACTUALIZACION al que donó.
    //           Si se completó el set: SET_COMPLETADO a todos + el premio.
    //           Si se completaron todos: JUEGO_COMPLETADO a todos.
    //           Si no se pudo: MENSAJE_CHAT tipo ERROR con el motivo.
    DONAR_AL_CENTRO = 0x40,

    // Dona oro al set de dinero.
    // Se envía: DONAR_ORO | uint32_t cantidad
    // Devuelve: igual que DONAR_AL_CENTRO (el inventario se actualiza solo si cambia).
    DONAR_ORO = 0x41,

    // Botón "Código Multiplayer" en settings.
    // Se envía: PEDIR_CODIGO_MULTIPLAYER |
    // Devuelve: CODIGO_MULTIPLAYER
    PEDIR_CODIGO_MULTIPLAYER = 0x50,


    // El servidor usa el comerciante con el que el jugador interactuo por ultima vez
    // Se envía: CONSULTAR_CATALOGO
    // Devuelve: MENSAJE_CHAT tipo NPC con el catalogo
    CONSULTAR_CATALOGO = 0x60,

    // Se envía: COMPRAR | string item | uint8_t cantidad
    // Devuelve: INVENTARIO_ACTUALIZACION + MENSAJE_CHAT tipo NPC con el resultado
    COMPRAR = 0x61,
    
    // Se envía: VENDER | string item | uint8_t cantidad
    // Devuelve: igual que COMPRAR
    VENDER = 0x62,

    // Dona al set del mueble del centro comunitario con el que se hablo
    // Se envía: AGREGAR_AL_SET | string item | uint16_t cantidad
    // Devuelve: MENSAJE_CHAT con el resultado, INVENTARIO_ACTUALIZACION si dono algo
    AGREGAR_AL_SET = 0x63,
    
    // Se envía: CONSULTAR_SET |
    // Devuelve: MENSAJE_CHAT con el progreso del set
    CONSULTAR_SET = 0x64,

    // Cheat del admin (el que creo la partida). Accion y objetivo viajan como enums de 1 byte.
    // Se envía: CHEAT | uint8_t accion | uint8_t objetivo | uint32_t cantidad
    // Devuelve: MENSAJE_CHAT tipo SISTEMA si se aplico, o tipo ERROR si no se pudo
    CHEAT = 0x70,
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
    // Se envía: JUGADOR_CREADO | uint32_t id_jugador | AparienciaDTO | datos_mapa |
    // datos_inventario
    JUGADOR_CREADO = 0x02,

    // Va dentro de  CAMBIO_MAPA
    // Se envía: MAPA_DATA | string nombre | uint16_t ancho_tiles | uint16_t alto_tiles |
    //           terreno [ ancho * alto ] | uint16_t cant_objetos [ tipo | x | y ]
    MAPA_DATA = 0x03,

    // Respuesta a LISTAR.
    // Se envía: LISTA_PARTIDAS | uint16_t cant [ string nombre_partida | string nombre_personaje_en
    // esa partida | uint8_t es_multiplayer ]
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
    // Se envía: SNAPSHOT |
    //   uint16_t cant_jugadores [ id | x | y | dir | esta_moviendose | vida | energia | oro] |
    //   uint16_t cant_enemigos  [ id | x | y | esta_moviendose |dir | esta_caido ] |
    //   uint16_t cant_proyectiles [ id | tipo | x | y ]

    SNAPSHOT = 0x10,

    // Inventario propio, solo al dueño.
    // Cuándo: cada vez que cambia.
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

    // Cuando se agrega un cofre, deco, cultivo plantado. Tambien al entrar a un mapa, uno por cada
    // objeto que ya esta.
    // Se envía: OBJETO_AGREGADO | uint32_t id | uint8_t tipo_objeto | uint16_t x |  uint16_t y |
    // uint8_t estado
    OBJETO_AGREGADO = 0x14,

    // Cambio de estado de un objeto fijo: cultivo regado o que crecio, mineral que se va rompiendo,
    // vaca lista para ordeñar.
    // Se envía: OBJETO_ACTUALIZADO | uint32_t id | uint8_t estado
    OBJETO_ACTUALIZADO = 0x15,

    // Cultivo cosechado, mineral picado, objeto sacado.
    // Se envía: OBJETO_ELIMINADO | uint32_t id
    OBJETO_ELIMINADO = 0x16,

    // Tile cavado con la pala.
    // Se envía: TERRENO_ACTUALIZADO | TipoTerreno tipo | uint16_t x_tile | uint16_t y_tile
    TERRENO_ACTUALIZADO = 0x17,


    // Un personaje (jugador o enemigo) uso una herramienta, atacó, esta esperadno revivir o murió.
    // El cliente
    // anima y suena para todos los del mapa.
    // Se envía: ACCION | uint32_t id | ACCION_REALIZADA accion (ATACAR/REGAR/PICAR/CAVAR...) |
    // Direccion dir
    ACCION_REALIZADA = 0x18,

    // Cae sangre en la zona (jugador muerto o gravemente herido).
    // Se envía: SANGRE | uint16_t x | uint16_t y
    SANGRE = 0x20,
    // Cuándo: al empezar cada día.
    // Se envía: INICIO_DIA | uint32_t numero_dia | catálogo del día de Robin
    INICIO_DIA = 0x21,

    // Cuándo: a las 2 am, o cuando todos están inconscientes.
    // Aparece la pantalla de "Ok".
    // Se envía: FIN_DIA | uint8_t motivo (reloj 2am / todos inconscientes)
    FIN_DIA = 0x22,

    // Cuándo: cada vez que alguien da el Ok.
    // Se envía: ESPERANDO_JUGADORES | uint8_t confirmados | uint8_t total
    ESPERANDO_JUGADORES = 0x23,


    JUGADOR_INCONSCIENTE =0x24,

    // Le ofrece al jugador irse a dormir (clickeo su cama).
    // Se envía: OFRECER_DORMIR |
    OFRECER_DORMIR = 0x25,

    // Línea de chat: público, privado, respuesta de NPC o aviso del ERROR
    // (inventario lleno, oro insuficiente, herramienta incorrecta...).
    // Se envía: MENSAJE_CHAT | uint8_t tipo (PUBLICO/PRIVADO/NPC/ERROR) | string emisor |string
    // texto
    MENSAJE_CHAT = 0x30,

    // Cuándo: otro jugador te ofrece un regalo (el cliente muestra aceptar/rechazar).
    // Se envía: REGALO_RECIBIDO | uint32_t id_origen | objeto | calidad | cantidad
    REGALO_RECIBIDO = 0x31,

    // Cuándo: el destinatario respondió tu regalo.
    // Se envía: RESULTADO_REGALO | uint8_t aceptado |  string destinatario
    RESULTADO_REGALO = 0x32,


    // Cuándo: un cultivo necesita riego o está listo, o una vaca puede ordeñarse.
    // Se envía: NOTIFICACION | uint8_t tipo | uint32_t id_entidad
    NOTIFICACION = 0x40,


    // Respuesta a CONSULTAR_CATALOGO
    // Se envía: CATALOGO_NPC | uint32_t id_npc | uint16_t cant [ uint16_t id_item | string nombre |
    // uint16_t precio ]
    CATALOGO_NPC = 0x41,

    // Estado del centro. Tras cada donación va a todos; al interactuar con el edificio,
    // solo al jugador que interactuó.
    // Se envía: CENTRO_COMUNITARIO | uint8_t cant_sets [ uint8_t id_set | uint8_t completo |
    //           uint8_t cant_requisitos [ uint8_t requisito | uint16_t progreso | uint16_t
    //           requerido ] ]
    CENTRO_COMUNITARIO = 0x50,

    // Se envía: SET_COMPLETADO | uint8_t id_set      (a todos)
    SET_COMPLETADO = 0x52,

    // Se envía: JUEGO_COMPLETADO |                   (a todos)
    JUEGO_COMPLETADO = 0x53,


};

#endif
