#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "common/common_liberror.h"
#include "tests/fixtures.h"

// CIERRES DE CONEXIÓN

TEST_F(ClienteYSkt, servidor_cierra) {
    skt.cerrar();
    EXPECT_FALSE(cliente.recibir_mensaje().has_value());
}

TEST_F(SktYServidor, cliente_cierra_en_lobby) {
    skt.cerrar();
    EXPECT_FALSE(servidor.recibir_pedido().has_value());
}

TEST_F(SktYServidor, cliente_cierra_en_juego) {
    skt.cerrar();
    EXPECT_FALSE(servidor.recibir_accion().has_value());
}

TEST_F(SktYServidor, corte_a_mitad_de_mensaje) {
    skt.escribir({OP_CREAR});  // llega el opcode y se corta
    skt.cerrar();
    EXPECT_THROW(servidor.recibir_pedido(), LibError);
}

// OPCODES Y DATOS INVALIDOS

TEST_F(SktYServidor, opcode_invalido_en_lobby) {
    skt.escribir({OP_INVALIDO});
    EXPECT_THROW(servidor.recibir_pedido(), std::invalid_argument);
}

TEST_F(SktYServidor, opcode_invalido_en_juego) {
    skt.escribir({OP_INVALIDO});
    EXPECT_THROW(servidor.recibir_accion(), std::invalid_argument);
}

TEST_F(ClienteYSkt, opcode_invalido_de_servidor) {
    skt.escribir({OP_INVALIDO});
    EXPECT_THROW(cliente.recibir_mensaje(), std::runtime_error);
}

TEST_F(ClienteYSkt, respuesta_lobby_con_opcode_invalido) {
    skt.escribir({OP_INVALIDO});
    EXPECT_THROW(cliente.recibir_respuesta_lobby(), std::runtime_error);
}

TEST_F(ClienteYSkt, respuesta_lobby_con_tipo_invalido) {
    // El primer byte esta bien pero el tipo de pedido de la rta no existe
    skt.escribir({OP_RESPUESTA_LOBBY, OP_INVALIDO, BYTE_EXITO});
    EXPECT_THROW(cliente.recibir_respuesta_lobby(), std::runtime_error);
}

TEST_F(ClienteYSkt, pedido_que_no_es_de_lobby) {
    // INICIAR_MOVIMIENTO es una accion de juego, no un pedido de lobby
    EXPECT_THROW(cliente.enviar_pedido({OpcodeCliente::INICIAR_MOVIMIENTO, "", 0}),
                 std::runtime_error);
}

TEST_F(ClienteYServidor, nombre_demasiado_largo) {
    const std::string nombre(LARGO_MAXIMO_STRING + 1, 'x');
    EXPECT_THROW(cliente.enviar_pedido({OpcodeCliente::CREAR_PARTIDA, nombre, 2}),
                 std::length_error);
}

// Mensajes pegados

TEST_F(SktYServidor, dos_pedidos_juntos) {
    skt.escribir({OP_UNIRSE, 0x00, 0x04, 'm', 'i', 'n', 'a', OP_LISTAR});
    const auto primero = servidor.recibir_pedido();
    const auto segundo = servidor.recibir_pedido();
    ASSERT_TRUE(primero.has_value());
    ASSERT_TRUE(segundo.has_value());
    EXPECT_EQ(primero->tipo, OpcodeCliente::UNIRSE);
    EXPECT_EQ(primero->nombre_partida, "mina");
    EXPECT_EQ(segundo->tipo, OpcodeCliente::LISTAR);
}
