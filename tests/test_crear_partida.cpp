#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, crear_partida) {
    cliente.enviar_pedido({OpcodeCliente::CREAR_PARTIDA, "mina", 2});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCliente::CREAR_PARTIDA);
    EXPECT_EQ(pedido->nombre_partida, "mina");
    EXPECT_EQ(pedido->max_jugadores, 2);
}

TEST_F(ClienteYSkt, crear_partida) {
    cliente.enviar_pedido({OpcodeCliente::CREAR_PARTIDA, "mina", 2});
    cliente.apagar();
    // CREAR | largo del nombre (2 bytes) | "mina" | max_jugadores
    const Bytes esperado = {OP_CREAR, 0x00, 0x04, 'm', 'i', 'n', 'a', 2};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, crear_partida) {
    skt.escribir({OP_CREAR, 0x00, 0x04, 'm', 'i', 'n', 'a', 2});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->nombre_partida, "mina");
    EXPECT_EQ(pedido->max_jugadores, 2);
}

TEST_F(SktYServidor, respuesta_crear) {
    servidor.enviar_respuesta_lobby({OpcodeCliente::CREAR_PARTIDA, true, 258, {}});
    servidor.apagar();
    // RESPUESTA_LOBBY | tipo | exito | id en 4 bytes (258 = 0x00000102)
    const Bytes esperado = {OP_RESPUESTA_LOBBY, OP_CREAR, BYTE_EXITO, 0x00, 0x00, 0x01, 0x02};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(ClienteYSkt, respuesta_crear) {
    skt.escribir({OP_RESPUESTA_LOBBY, OP_CREAR, BYTE_EXITO, 0x00, 0x00, 0x01, 0x02});
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    EXPECT_EQ(respuesta.tipo, OpcodeCliente::CREAR_PARTIDA);
    EXPECT_TRUE(respuesta.exito);
    EXPECT_EQ(respuesta.id_jugador, 258U);
}
