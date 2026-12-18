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
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::INICIAR_MOVIMIENTO;
    EXPECT_THROW(cliente.enviar_pedido(pedido), std::runtime_error);
}

TEST_F(ClienteYServidor, nombre_demasiado_largo) {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::CREAR_PARTIDA;
    pedido.nombre_partida = std::string(LARGO_MAXIMO_STRING + 1, 'x');
    EXPECT_THROW(cliente.enviar_pedido(pedido), std::length_error);
}

TEST_F(SktYServidor, dos_pedidos_juntos) {
    // UNIRSE (codigo 258, "dana") y a continuacion un LISTAR ("dana")
    skt.escribir({OP_UNIRSE, 0x00, 0x00, 0x01,      0x02, 0x00, 0x04, 'd', 'a', 'n', 'a',
                  0x00,      0x00, 0x00, OP_LISTAR, 0x00, 0x04, 'd',  'a', 'n', 'a'});
    const auto primero = servidor.recibir_pedido();
    const auto segundo = servidor.recibir_pedido();
    ASSERT_TRUE(primero.has_value());
    ASSERT_TRUE(segundo.has_value());
    EXPECT_EQ(primero->tipo, OpcodeCS::UNIRSE);
    EXPECT_EQ(primero->codigo, 258U);
    EXPECT_EQ(primero->nombre_personaje, "dana");
    EXPECT_EQ(segundo->tipo, OpcodeCS::LISTAR);
    EXPECT_EQ(segundo->nombre_personaje, "dana");
}
