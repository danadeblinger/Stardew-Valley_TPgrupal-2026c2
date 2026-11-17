#include <variant>

#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, jugador_creado) {
    JugadorCreadoMensaje creado;
    creado.id_jugador = 2;
    creado.mapa.nombre = "pueblo";
    creado.mapa.ancho_tiles = 2;
    creado.mapa.alto_tiles = 1;
    creado.mapa.terreno = {TipoTerreno::PASTO_1, TipoTerreno::AGUA};
    creado.mapa.objetos.push_back(ObjetoMapaDTO{1, 48.0F, 16.0F});
    creado.inventario.capacidad_maxima = 9;
    creado.inventario.casilleros.push_back(
            CasilleroDTO{TipoObjeto::PICO, 3, Calidad::EXCELENTE, false});
    creado.inventario.casilleros.push_back(
            CasilleroDTO{TipoObjeto::NINGUNO, 0, Calidad::BASE, true});
    servidor.enviar_mensaje(creado);
    const auto recibido = cliente.recibir_mensaje();
    ASSERT_TRUE(recibido.has_value());

    const JugadorCreadoMensaje& r = std::get<JugadorCreadoMensaje>(*recibido);
    EXPECT_EQ(r.id_jugador, 2U);
    EXPECT_EQ(r.mapa.nombre, "pueblo");
    EXPECT_EQ(r.mapa.ancho_tiles, 2U);
    EXPECT_EQ(r.mapa.alto_tiles, 1U);
    EXPECT_EQ(r.mapa.terreno, creado.mapa.terreno);
    ASSERT_EQ(r.mapa.objetos.size(), 1U);
    EXPECT_EQ(r.mapa.objetos[0].tipo, 1);
    EXPECT_FLOAT_EQ(r.mapa.objetos[0].x, 48.0F);
    EXPECT_FLOAT_EQ(r.mapa.objetos[0].y, 16.0F);
    EXPECT_EQ(r.inventario.capacidad_maxima, 9);
    ASSERT_EQ(r.inventario.casilleros.size(), 2U);

    const CasilleroDTO& herramienta = r.inventario.casilleros[0];
    EXPECT_EQ(herramienta.objeto, TipoObjeto::PICO);
    EXPECT_EQ(herramienta.cantidad, 3);
    EXPECT_EQ(herramienta.calidad, Calidad::EXCELENTE);
    EXPECT_FALSE(herramienta.esta_vacio);
    EXPECT_TRUE(r.inventario.casilleros[1].esta_vacio);
}

TEST_F(SktYServidor, jugador_creado) {
    JugadorCreadoMensaje creado;
    creado.id_jugador = 2;
    creado.mapa.nombre = "ab";
    creado.mapa.ancho_tiles = 2;
    creado.mapa.alto_tiles = 1;
    creado.mapa.terreno = {TipoTerreno::PASTO_1, TipoTerreno::AGUA};
    creado.mapa.objetos.push_back(ObjetoMapaDTO{1, 1.5F, 2.0F});
    creado.inventario.capacidad_maxima = 9;
    creado.inventario.casilleros.push_back(
            CasilleroDTO{TipoObjeto::PICO, 3, Calidad::EXCELENTE, false});
    servidor.enviar_mensaje(creado);
    servidor.apagar();

    const Bytes esperado = {
            OP_JUGADOR_CREADO,
            0x00,
            0x00,
            0x00,
            0x02,  // id del jugador (4 bytes)
            0x00,
            0x02,
            'a',
            'b',  // nombre del mapa con largo (2 bytes) y texto
            0x00,
            0x02,  // ancho en tiles
            0x00,
            0x01,  // alto en tiles
            0x00,
            0x03,  // terreno: PASTO_1 (0) y AGUA (3)
            0x00,
            0x01,  // cant de objetos
            0x01,  // tipo del objeto
            0x3F,
            0xC0,
            0x00,
            0x00,  // x = 1.5
            0x40,
            0x00,
            0x00,
            0x00,  // y = 2.0
            0x09,  // capacidad del inventario
            0x00,
            0x01,  // cant de casilleros
            0x01,
            0x02,
            0x03  // objeto PICO, calidad EXCELENTE y cant
    };
    EXPECT_EQ(skt.leer_todo(), esperado);
}