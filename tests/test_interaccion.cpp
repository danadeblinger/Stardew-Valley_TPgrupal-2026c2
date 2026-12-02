#include <variant>

#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, EnviarYRecibirUsarObjeto) {
    UsarObjetoMensaje enviado{/* casillero = */ 2, /* x_tile = */ 15, /* y_tile = */ 30};
    cliente.enviar_accion(enviado);

    const auto recibido = servidor.recibir_accion();
    ASSERT_TRUE(recibido.has_value());

    const auto* usar = std::get_if<UsarObjetoMensaje>(&(*recibido));
    ASSERT_NE(usar, nullptr);
    EXPECT_EQ(usar->casillero, 2);
    EXPECT_EQ(usar->x_tile, 15);
    EXPECT_EQ(usar->y_tile, 30);
}

TEST_F(ClienteYServidor, EnviarYRecibirMensajeChat) {
    MensajeChat enviado{TipoChat::PUBLICO, "Martita", "Vamos a las mazmorras?"};
    servidor.enviar_mensaje(enviado);

    const auto recibido = cliente.recibir_mensaje();
    ASSERT_TRUE(recibido.has_value());

    const auto* chat = std::get_if<MensajeChat>(&(*recibido));
    ASSERT_NE(chat, nullptr);
    EXPECT_EQ(chat->tipo, TipoChat::PUBLICO);
    EXPECT_EQ(chat->emisor, "Martita");
    EXPECT_EQ(chat->texto, "Vamos a las mazmorras?");
}

TEST_F(ClienteYServidor, EnviarYRecibirInventarioActualizado) {
    InventarioDTO inventario;
    inventario.capacidad_maxima = 9;
    inventario.casilleros.push_back(CasilleroDTO{TipoObjeto::PICO, 1, Calidad::BASE, false});

    servidor.enviar_mensaje(InventarioActualizadoMensaje{inventario});

    const auto recibido = cliente.recibir_mensaje();
    ASSERT_TRUE(recibido.has_value());

    const auto* inv = std::get_if<InventarioActualizadoMensaje>(&(*recibido));
    ASSERT_NE(inv, nullptr);
    EXPECT_EQ(inv->inventario.capacidad_maxima, 9);
    ASSERT_EQ(inv->inventario.casilleros.size(), 1U);
    EXPECT_EQ(inv->inventario.casilleros[0].objeto, TipoObjeto::PICO);
}
