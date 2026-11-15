#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYSkt, listar) {
    cliente.enviar_pedido({OpcodeCliente::LISTAR, "", 0});
    cliente.apagar();
    const Bytes esperado = {OP_LISTAR};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, listar) {
    skt.escribir({OP_LISTAR});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCliente::LISTAR);
}

TEST_F(ClienteYServidor, respuesta_listar) {
    servidor.enviar_respuesta_lobby({OpcodeCliente::LISTAR,
                                     true,
                                     0,
                                     {InfoPartida{"granja", 1, 4}, InfoPartida{"mina", 2, 2}}});
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    ASSERT_EQ(respuesta.partidas.size(), 2U);
    EXPECT_EQ(respuesta.partidas[0].nombre, "granja");
    EXPECT_EQ(respuesta.partidas[1].nombre, "mina");
    EXPECT_EQ(respuesta.partidas[1].jugadores_actuales, 2);
    EXPECT_EQ(respuesta.partidas[1].max_jugadores, 2);
}

TEST_F(SktYServidor, respuesta_listar) {
    servidor.enviar_respuesta_lobby({OpcodeCliente::LISTAR, true, 0, {InfoPartida{"mina", 1, 4}}});
    servidor.apagar();
    const Bytes esperado = {
            OP_RESPUESTA_LOBBY,
            OP_LISTAR,
            BYTE_EXITO,
            0x00,
            0x01,  // cantidad de partidas
            0x00,
            0x04,
            'm',
            'i',
            'n',
            'a',  // nombre con largo 2 bytes y texto
            1,    // jugadores actuales
            4     // jugadores maximos
    };
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(ClienteYSkt, respuesta_listar) {
    skt.escribir({OP_RESPUESTA_LOBBY, OP_LISTAR, BYTE_EXITO, 0x00, 0x01, 0x00, 0x04, 'm', 'i', 'n',
                  'a', 1, 4});
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    EXPECT_EQ(respuesta.tipo, OpcodeCliente::LISTAR);
    ASSERT_EQ(respuesta.partidas.size(), 1U);
    EXPECT_EQ(respuesta.partidas[0].nombre, "mina");
    EXPECT_EQ(respuesta.partidas[0].jugadores_actuales, 1);
    EXPECT_EQ(respuesta.partidas[0].max_jugadores, 4);
}