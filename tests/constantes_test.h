#ifndef CONSTANTES_TEST_H
#define CONSTANTES_TEST_H

#define PUERTO_TEST "34567"
#define TAMANIO_LECTURA 64U

// no usamos los enums del protocolo para que el 
// test falle si se cambian por error
#define OP_CREAR 0x01
#define OP_UNIRSE 0x02
#define OP_LISTAR 0x03
#define OP_INICIAR_MOVIMIENTO 0x10
#define OP_DETENER_MOVIMIENTO 0x11
#define OP_RESPUESTA_LOBBY 0x01
#define OP_JUGADOR_CREADO 0x02
#define OP_SNAPSHOT 0x10
#define OP_INVALIDO 0x7F

#define BYTE_EXITO 0x01
#define BYTE_FALLO 0x00
#define BYTE_VERDADERO 0x01
#define BYTE_ARRIBA 0x01
#define BYTE_ABAJO 0x02

// El largo de un string viaja en 2 bytes
#define LARGO_MAXIMO_STRING 65535

#endif
