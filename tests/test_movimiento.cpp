#include <variant>

#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, iniciar_movimiento) {
    cliente.enviar_accion(IniciarMovimientoMensaje{Direccion::IZQUIERDA});
    const auto accion = servidor.recibir_accion();
    ASSERT_TRUE(accion.has_value());
    ASSERT_TRUE(std::holds_alternative<IniciarMovimientoMensaje>(*accion));
    EXPECT_EQ(std::get<IniciarMovimientoMensaje>(*accion).direccion, Direccion::IZQUIERDA);
}

TEST_F(ClienteYServidor, detener_movimiento) {
    cliente.enviar_accion(DetenerMovimientoMensaje{});
    const auto accion = servidor.recibir_accion();
    ASSERT_TRUE(accion.has_value());
    EXPECT_TRUE(std::holds_alternative<DetenerMovimientoMensaje>(*accion));
}

TEST_F(ClienteYServidor, varias_acciones_seguidas) {
    cliente.enviar_accion(IniciarMovimientoMensaje{Direccion::ARRIBA});
    cliente.enviar_accion(DetenerMovimientoMensaje{});
    cliente.enviar_accion(IniciarMovimientoMensaje{Direccion::DERECHA});

    const auto primera = servidor.recibir_accion();
    const auto segunda = servidor.recibir_accion();
    const auto tercera = servidor.recibir_accion();

    ASSERT_TRUE(primera.has_value());
    ASSERT_TRUE(segunda.has_value());
    ASSERT_TRUE(tercera.has_value());
    ASSERT_TRUE(std::holds_alternative<IniciarMovimientoMensaje>(*primera));
    EXPECT_EQ(std::get<IniciarMovimientoMensaje>(*primera).direccion, Direccion::ARRIBA);
    EXPECT_TRUE(std::holds_alternative<DetenerMovimientoMensaje>(*segunda));
    ASSERT_TRUE(std::holds_alternative<IniciarMovimientoMensaje>(*tercera));
    EXPECT_EQ(std::get<IniciarMovimientoMensaje>(*tercera).direccion, Direccion::DERECHA);
}

TEST_F(ClienteYSkt, iniciar_movimiento) {
    cliente.enviar_accion(IniciarMovimientoMensaje{Direccion::ARRIBA});
    cliente.apagar();
    const Bytes esperado = {OP_INICIAR_MOVIMIENTO, BYTE_ARRIBA};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(ClienteYSkt, detener_movimiento) {
    cliente.enviar_accion(DetenerMovimientoMensaje{});
    cliente.apagar();
    const Bytes esperado = {OP_DETENER_MOVIMIENTO};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, iniciar_movimiento) {
    skt.escribir({OP_INICIAR_MOVIMIENTO, BYTE_ARRIBA});
    const auto accion = servidor.recibir_accion();
    ASSERT_TRUE(accion.has_value());
    ASSERT_TRUE(std::holds_alternative<IniciarMovimientoMensaje>(*accion));
    EXPECT_EQ(std::get<IniciarMovimientoMensaje>(*accion).direccion, Direccion::ARRIBA);
}

TEST_F(SktYServidor, detener_movimiento) {
    skt.escribir({OP_DETENER_MOVIMIENTO});
    const auto accion = servidor.recibir_accion();
    ASSERT_TRUE(accion.has_value());
    EXPECT_TRUE(std::holds_alternative<DetenerMovimientoMensaje>(*accion));
}
