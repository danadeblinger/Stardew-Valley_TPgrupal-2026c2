#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, unirse) {
    cliente.enviar_pedido({OpcodeCliente::UNIRSE, "mina", 0});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCliente::UNIRSE);
    EXPECT_EQ(pedido->nombre_partida, "mina");
}

TEST_F(ClienteYSkt, unirse) {
    cliente.enviar_pedido({OpcodeCliente::UNIRSE, "mina", 0});
    cliente.apagar();
    // UNIRSE | largo del nombre (2 bytes) | "mina"
    const Bytes esperado = {OP_UNIRSE, 0x00, 0x04, 'm', 'i', 'n', 'a'};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, unirse) {
    skt.escribir({OP_UNIRSE, 0x00, 0x04, 'm', 'i', 'n', 'a'});
    const auto pedido = servidor.recibir_pedido();
    ASSERT_TRUE(pedido.has_value());
    EXPECT_EQ(pedido->tipo, OpcodeCliente::UNIRSE);
    EXPECT_EQ(pedido->nombre_partida, "mina");
}

TEST_F(SktYServidor, respuesta_unirse_fallida) {
    // Si falla, no viaja el id
    servidor.enviar_respuesta_lobby({OpcodeCliente::UNIRSE, false, 0, {}});
    servidor.apagar();
    const Bytes esperado = {OP_RESPUESTA_LOBBY, OP_UNIRSE, BYTE_FALLO};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(ClienteYSkt, respuesta_unirse_fallida) {
    // si el cliente lee de mas, falla en vez de colgarse
    skt.escribir({OP_RESPUESTA_LOBBY, OP_UNIRSE, BYTE_FALLO});
    skt.cerrar();  
    const RespuestaLobby respuesta = cliente.recibir_respuesta_lobby();
    EXPECT_EQ(respuesta.tipo, OpcodeCliente::UNIRSE);
    EXPECT_FALSE(respuesta.exito);
}