#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, crear_partida) {
    PedidoLobby enviado;
    enviado.tipo = OpcodeCS::CREAR_PARTIDA;
    enviado.nombre_partida = "mina";
    enviado.nombre_personaje = "dana";
    enviado.max_jugadores = 2;
    enviado.nombre_mundo = "valle";
    cliente.enviar_pedido(enviado);
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCS::CREAR_PARTIDA);
    EXPECT_EQ(pedido->nombre_partida, "mina");
    EXPECT_EQ(pedido->nombre_personaje, "dana");
    EXPECT_EQ(pedido->max_jugadores, 2);
    EXPECT_EQ(pedido->nombre_mundo, "valle");
}

TEST_F(ClienteYSkt, crear_partida) {
    PedidoLobby enviado;
    enviado.tipo = OpcodeCS::CREAR_PARTIDA;
    enviado.nombre_partida = "mina";
    enviado.nombre_personaje = "dana";
    enviado.max_jugadores = 2;
    enviado.nombre_mundo = "valle";
    cliente.enviar_pedido(enviado);
    cliente.apagar();
    // CREAR | largo (2 bytes) + "mina" | largo (2 bytes) + "dana" | estilo pelo | max_jugadores |
    // mundo
    const Bytes esperado = {OP_CREAR, 0x00, 0x04, 'm',  'i', 'n',  'a',  0x00, 0x04, 'd', 'a', 'n',
                            'a',      0x02, 0x00, 0x00, 2,   0x00, 0x05, 'v',  'a',  'l', 'l', 'e'};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, crear_partida) {
    skt.escribir({OP_CREAR, 0x00, 0x04, 'm',  'i', 'n',  'a',  0x00, 0x04, 'd', 'a', 'n',
                  'a',      0x02, 0x00, 0x00, 2,   0x00, 0x05, 'v',  'a',  'l', 'l', 'e'});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->nombre_partida, "mina");
    EXPECT_EQ(pedido->nombre_personaje, "dana");
    EXPECT_EQ(pedido->max_jugadores, 2);
    EXPECT_EQ(pedido->nombre_mundo, "valle");
}

TEST_F(SktYServidor, respuesta_crear) {
    RespuestaLobby respuesta;
    respuesta.tipo = OpcodeCS::CREAR_PARTIDA;
    respuesta.exito = true;
    respuesta.id_jugador = 258;
    servidor.enviar_respuesta_lobby(respuesta);
    servidor.apagar();
    // RESPUESTA_LOBBY | tipo | exito | id en 4 bytes (258 = 0x00000102)
    const Bytes esperado = {OP_RESPUESTA_LOBBY, OP_CREAR, BYTE_EXITO, 0x00, 0x00, 0x01, 0x02};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(ClienteYSkt, respuesta_crear) {
    skt.escribir({OP_RESPUESTA_LOBBY, OP_CREAR, BYTE_EXITO, 0x00, 0x00, 0x01, 0x02});
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    EXPECT_EQ(respuesta.tipo, OpcodeCS::CREAR_PARTIDA);
    EXPECT_TRUE(respuesta.exito);
    EXPECT_EQ(respuesta.id_jugador, 258U);
}
