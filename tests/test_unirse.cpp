#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, unirse) {
    PedidoLobby enviado;
    enviado.tipo = OpcodeCS::UNIRSE;
    enviado.codigo = 258;
    enviado.nombre_personaje = "dana";
    cliente.enviar_pedido(enviado);
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCS::UNIRSE);
    EXPECT_EQ(pedido->codigo, 258U);
    EXPECT_EQ(pedido->nombre_personaje, "dana");
}

TEST_F(ClienteYSkt, unirse) {
    PedidoLobby enviado;
    enviado.tipo = OpcodeCS::UNIRSE;
    enviado.codigo = 258;
    enviado.nombre_personaje = "dana";
    cliente.enviar_pedido(enviado);
    cliente.apagar();
    // UNIRSE | codigo (4 bytes) | largo (2 bytes) + "dana"
    const Bytes esperado = {OP_UNIRSE, 0x00, 0x00, 0x01, 0x02, 0x00, 0x04,
                            'd',       'a',  'n',  'a',  0x02, 0x00, 0x00};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, unirse) {
    skt.escribir(
            {OP_UNIRSE, 0x00, 0x00, 0x01, 0x02, 0x00, 0x04, 'd', 'a', 'n', 'a', 0x02, 0x00, 0x00});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCS::UNIRSE);
    EXPECT_EQ(pedido->codigo, 258U);
    EXPECT_EQ(pedido->nombre_personaje, "dana");
}

TEST_F(SktYServidor, respuesta_unirse_fallida) {
    // Si falla, no viaja el id
    RespuestaLobby respuesta;
    respuesta.tipo = OpcodeCS::UNIRSE;
    respuesta.exito = false;
    servidor.enviar_respuesta_lobby(respuesta);
    servidor.apagar();
    const Bytes esperado = {OP_RESPUESTA_LOBBY, OP_UNIRSE, BYTE_FALLO};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(ClienteYSkt, respuesta_unirse_fallida) {
    // si el cliente lee de mas, falla en vez de colgarse
    skt.escribir({OP_RESPUESTA_LOBBY, OP_UNIRSE, BYTE_FALLO});
    skt.cerrar();
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    EXPECT_EQ(respuesta.tipo, OpcodeCS::UNIRSE);
    EXPECT_FALSE(respuesta.exito);
}
