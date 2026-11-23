#include <variant>

#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, jugador_creado) {
    JugadorCreadoMensaje creado;
    creado.id_jugador = 2;
    creado.mapa.nombre = "pueblo";
    creado.mapa.ancho_tiles = 2;
    creado.mapa.alto_tiles = 1;
    creado.mapa.suelo = {1, 2};
    creado.mapa.suelo_detalles = {0, 3};
    creado.mapa.decoracion = {0, 0};
    creado.mapa.techo = {4, 0};
    creado.inventario.capacidad_maxima = 9;
    creado.inventario.casilleros.push_back(
            CasilleroDTO{TipoObjeto::PICO, 3, Calidad::EXCELENTE, false});
    servidor.enviar_mensaje(creado);
    const auto recibido = cliente.recibir_mensaje();
    ASSERT_TRUE(recibido.has_value());
    const JugadorCreadoMensaje& r = std::get<JugadorCreadoMensaje>(*recibido);
    EXPECT_EQ(r.id_jugador, 2U);
    EXPECT_EQ(r.mapa.nombre, "pueblo");
    EXPECT_EQ(r.mapa.suelo, creado.mapa.suelo);
    EXPECT_EQ(r.mapa.suelo_detalles, creado.mapa.suelo_detalles);
    EXPECT_EQ(r.mapa.decoracion, creado.mapa.decoracion);
    EXPECT_EQ(r.mapa.techo, creado.mapa.techo);
    ASSERT_EQ(r.inventario.casilleros.size(), 1U);
    EXPECT_EQ(r.inventario.casilleros[0].objeto, TipoObjeto::PICO);
    EXPECT_EQ(r.inventario.casilleros[0].cantidad, 3);
}
