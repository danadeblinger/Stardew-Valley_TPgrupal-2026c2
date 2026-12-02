#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, EnviarYRecibirCheat) {
    CheatMensaje enviado{AccionCheat::COMPLETAR, ObjetivoCheat::TODOS_LOS_SETS, 0};
    cliente.enviar_accion(enviado);

    const auto recibido = servidor.recibir_accion();
    ASSERT_TRUE(recibido.has_value());
    const auto* cheat = std::get_if<CheatMensaje>(&(*recibido));
    ASSERT_NE(cheat, nullptr);
    EXPECT_EQ(cheat->accion, AccionCheat::COMPLETAR);
    EXPECT_EQ(cheat->objetivo, ObjetivoCheat::TODOS_LOS_SETS);
}

TEST_F(ClienteYServidor, EnviarYRecibirCompraYCatalogo) {
    cliente.enviar_accion(ComprarMensaje{"semilla_papa", 3});
    const auto recibido = servidor.recibir_accion();
    ASSERT_TRUE(recibido.has_value());
    const auto* compra = std::get_if<ComprarMensaje>(&(*recibido));
    ASSERT_NE(compra, nullptr);
    EXPECT_EQ(compra->item, "semilla_papa");
    EXPECT_EQ(compra->cantidad, 3);
}

TEST_F(ClienteYServidor, EnviarYRecibirFinDia) {
    servidor.enviar_mensaje(FinDiaMensaje{"Son las 2:00 AM"});
    const auto recibido = cliente.recibir_mensaje();
    ASSERT_TRUE(recibido.has_value());
    const auto* fin = std::get_if<FinDiaMensaje>(&(*recibido));
    ASSERT_NE(fin, nullptr);
    EXPECT_EQ(fin->motivo, "Son las 2:00 AM");
}
