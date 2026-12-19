#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYSkt, listar) {
    PedidoLobby enviado;
    enviado.tipo = OpcodeCS::LISTAR;
    enviado.nombre_personaje = "agus";
    cliente.enviar_pedido(enviado);
    cliente.apagar();
    const Bytes esperado = {OP_LISTAR, 0x00, 0x04, 'a', 'g', 'u', 's'};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, listar) {
    skt.escribir({OP_LISTAR, 0x00, 0x04, 'a', 'g', 'u', 's'});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCS::LISTAR);
    EXPECT_EQ(pedido->nombre_personaje, "agus");
}

TEST_F(ClienteYServidor, respuesta_listar) {
    RespuestaLobby enviada;
    enviada.tipo = OpcodeCS::LISTAR;
    enviada.exito = true;
    enviada.partidas = {InfoPartida{1, "granja", "agus", 1, 4, false},
                        InfoPartida{2, "mina", "dana", 2, 2, true}};
    servidor.enviar_respuesta_lobby(enviada);
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    ASSERT_EQ(respuesta.partidas.size(), 2U);
    EXPECT_EQ(respuesta.partidas[1].id, 2U);
    EXPECT_EQ(respuesta.partidas[1].nombre, "mina");
    EXPECT_EQ(respuesta.partidas[1].duenio, "dana");
    EXPECT_EQ(respuesta.partidas[1].jugadores_actuales, 2);
    EXPECT_EQ(respuesta.partidas[1].max_jugadores, 2);
    EXPECT_TRUE(respuesta.partidas[1].es_multiplayer);
}

TEST_F(SktYServidor, respuesta_listar) {
    RespuestaLobby respuesta;
    respuesta.tipo = OpcodeCS::LISTAR;
    respuesta.exito = true;
    respuesta.partidas = {InfoPartida{1, "mina", "agus", 1, 4, false}};
    servidor.enviar_respuesta_lobby(respuesta);
    servidor.apagar();
    const Bytes esperado = {
            OP_RESPUESTA_LOBBY,
            OP_LISTAR,
            BYTE_EXITO,
            0x00,
            0x01,  // cantidad de partidas
            0x00,
            0x00,
            0x00,
            0x01,  // id = 1
            0x00,
            0x04,
            'm',
            'i',
            'n',
            'a',  // nombre
            0x00,
            0x04,
            'a',
            'g',
            'u',
            's',  // duenio
            1,    // jugadores actuales
            4,    // jugadores maximos
            0,  // es_multiplayer = false
            0,  // estilo_pelo
            0,  // color_remera
            0   // color_pantalon
            };
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(ClienteYSkt, respuesta_listar) {
    skt.escribir({OP_RESPUESTA_LOBBY,
                  OP_LISTAR,
                  BYTE_EXITO,
                  0x00,
                  0x01,  // cantidad de partidas
                  0x00,
                  0x00,
                  0x00,
                  0x01,  // id = 1
                  0x00,
                  0x04,
                  'm',
                  'i',
                  'n',
                  'a',  // nombre
                  0x00,
                  0x04,
                  'a',
                  'g',
                  'u',
                  's',  // duenio
                  1,    // jugadores actuales
                  4,    // jugadores maximos
                  0, 0, 0, 0}); // es_multiplayer, estilo_pelo, color_remera, color_pantalon
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    EXPECT_EQ(respuesta.tipo, OpcodeCS::LISTAR);
    ASSERT_EQ(respuesta.partidas.size(), 1U);
    EXPECT_EQ(respuesta.partidas[0].id, 1U);
    EXPECT_EQ(respuesta.partidas[0].nombre, "mina");
    EXPECT_EQ(respuesta.partidas[0].duenio, "agus");
    EXPECT_EQ(respuesta.partidas[0].jugadores_actuales, 1);
    EXPECT_EQ(respuesta.partidas[0].max_jugadores, 4);
    EXPECT_FALSE(respuesta.partidas[0].es_multiplayer);
}
