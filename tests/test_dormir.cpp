#include <variant>

#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, dormir) {
    cliente.enviar_accion(DormirMensaje{});
    const auto accion = servidor.recibir_accion();
    ASSERT_TRUE(accion.has_value());
    EXPECT_TRUE(std::holds_alternative<DormirMensaje>(*accion));
}

TEST_F(ClienteYServidor, ofrecer_dormir) {
    servidor.enviar_mensaje(OfrecerDormirMensaje{});
    const auto recibido = cliente.recibir_mensaje();
    ASSERT_TRUE(recibido.has_value());
    EXPECT_TRUE(std::holds_alternative<OfrecerDormirMensaje>(*recibido));
}
