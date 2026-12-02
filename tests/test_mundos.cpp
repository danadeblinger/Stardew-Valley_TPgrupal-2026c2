#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYSkt, listar_mundos) {
    PedidoLobby enviado;
    enviado.tipo = OpcodeCS::LISTAR_MUNDOS;
    cliente.enviar_pedido(enviado);
    cliente.apagar();
    // el pedido es solo el opcode
    const Bytes esperado = {OP_LISTAR_MUNDOS};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, listar_mundos) {
    skt.escribir({OP_LISTAR_MUNDOS});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCS::LISTAR_MUNDOS);
}

TEST_F(ClienteYServidor, respuesta_listar_mundos) {
    RespuestaLobby enviada;
    enviada.tipo = OpcodeCS::LISTAR_MUNDOS;
    enviada.exito = true;
    enviada.mundos = {"default_valley", "isla"};
    servidor.enviar_respuesta_lobby(enviada);
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    EXPECT_EQ(respuesta.tipo, OpcodeCS::LISTAR_MUNDOS);
    EXPECT_TRUE(respuesta.exito);
    ASSERT_EQ(respuesta.mundos.size(), 2U);
    EXPECT_EQ(respuesta.mundos[0], "default_valley");
    EXPECT_EQ(respuesta.mundos[1], "isla");
}

TEST_F(SktYServidor, respuesta_listar_mundos) {
    RespuestaLobby respuesta;
    respuesta.tipo = OpcodeCS::LISTAR_MUNDOS;
    respuesta.exito = true;
    respuesta.mundos = {"isla"};
    servidor.enviar_respuesta_lobby(respuesta);
    servidor.apagar();
    // RESPUESTA_LOBBY | tipo | exito | cantidad (2 bytes) | largo (2 bytes) + "isla"
    const Bytes esperado = {OP_RESPUESTA_LOBBY,
                            OP_LISTAR_MUNDOS,
                            BYTE_EXITO,
                            0x00,
                            0x01,
                            0x00,
                            0x04,
                            'i',
                            's',
                            'l',
                            'a'};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(ClienteYSkt, respuesta_listar_mundos) {
    skt.escribir({OP_RESPUESTA_LOBBY, OP_LISTAR_MUNDOS, BYTE_EXITO, 0x00, 0x01, 0x00, 0x04, 'i',
                  's', 'l', 'a'});
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    EXPECT_EQ(respuesta.tipo, OpcodeCS::LISTAR_MUNDOS);
    ASSERT_EQ(respuesta.mundos.size(), 1U);
    EXPECT_EQ(respuesta.mundos[0], "isla");
}
