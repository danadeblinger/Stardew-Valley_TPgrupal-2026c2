#include <variant>

#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, snapshot_con_jugador) {
    JuegoSnapshot snapshot;
    snapshot.jugadores.push_back(JugadorDTO{3, 1.5F, 32.25F, Direccion::ARRIBA, true});

    servidor.enviar_mensaje(snapshot);
    const auto recibido = cliente.recibir_mensaje();
    ASSERT_TRUE(recibido.has_value());

    const JuegoSnapshot& s = std::get<JuegoSnapshot>(*recibido);
    ASSERT_EQ(s.jugadores.size(), 1U);
    EXPECT_EQ(s.jugadores[0].id, 3U);
    EXPECT_FLOAT_EQ(s.jugadores[0].x, 1.5F);
    EXPECT_FLOAT_EQ(s.jugadores[0].y, 32.25F);
    EXPECT_EQ(s.jugadores[0].dir, Direccion::ARRIBA);
    EXPECT_TRUE(s.jugadores[0].esta_moviendose);
}

TEST_F(ClienteYServidor, snapshot_con_enemigo_e_item) {
    JuegoSnapshot snapshot;
    snapshot.enemigos.push_back(EnemigoDTO{7, 10.0F, 20.0F});
    snapshot.items.push_back(ObjetoDTO{9, TipoObjeto::ORO, 5.5F, 6.5F});

    servidor.enviar_mensaje(snapshot);
    const auto recibido = cliente.recibir_mensaje();

    ASSERT_TRUE(recibido.has_value());
    const JuegoSnapshot& s = std::get<JuegoSnapshot>(*recibido);
    ASSERT_EQ(s.enemigos.size(), 1U);
    EXPECT_EQ(s.enemigos[0].id, 7U);
    ASSERT_EQ(s.items.size(), 1U);
    EXPECT_EQ(s.items[0].tipo, TipoObjeto::ORO);
    EXPECT_FLOAT_EQ(s.items[0].x, 5.5F);
}

TEST_F(ClienteYServidor, snapshots_seguidos) {
    JuegoSnapshot con_jugador;
    con_jugador.jugadores.push_back(JugadorDTO{1, 0.0F, 0.0F, Direccion::ABAJO, false});
    JuegoSnapshot con_enemigo_e_item;
    con_enemigo_e_item.enemigos.push_back(EnemigoDTO{8, 3.0F, 4.0F});
    con_enemigo_e_item.items.push_back(ObjetoDTO{9, TipoObjeto::CARBON, 1.0F, 2.0F});

    servidor.enviar_mensaje(con_jugador);
    servidor.enviar_mensaje(con_enemigo_e_item);
    servidor.enviar_mensaje(con_jugador);

    const auto primero = cliente.recibir_mensaje();
    const auto segundo = cliente.recibir_mensaje();
    const auto tercero = cliente.recibir_mensaje();

    ASSERT_TRUE(primero.has_value());
    ASSERT_TRUE(segundo.has_value());
    ASSERT_TRUE(tercero.has_value());

    const JuegoSnapshot& s1 = std::get<JuegoSnapshot>(*primero);
    const JuegoSnapshot& s2 = std::get<JuegoSnapshot>(*segundo);
    const JuegoSnapshot& s3 = std::get<JuegoSnapshot>(*tercero);

    EXPECT_EQ(s1.jugadores.size(), 1U);
    EXPECT_EQ(s1.enemigos.size(), 0U);
    EXPECT_EQ(s2.jugadores.size(), 0U);
    ASSERT_EQ(s2.enemigos.size(), 1U);
    EXPECT_EQ(s2.enemigos[0].id, 8U);
    ASSERT_EQ(s2.items.size(), 1U);
    EXPECT_EQ(s2.items[0].tipo, TipoObjeto::CARBON);
    ASSERT_EQ(s3.jugadores.size(), 1U);
    EXPECT_EQ(s3.jugadores[0].id, 1U);
}

TEST_F(SktYServidor, snapshot_vacio) {
    servidor.enviar_mensaje(JuegoSnapshot{});
    servidor.apagar();
    // SNAPSHOT | jugadores (2 bytes) | enemigos (2 bytes) | items (2 bytes)
    const Bytes esperado = {OP_SNAPSHOT, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, snapshot_con_jugador) {
    JuegoSnapshot snapshot;
    snapshot.jugadores.push_back(JugadorDTO{3, 1.5F, 2.0F, Direccion::ABAJO, true});
    servidor.enviar_mensaje(snapshot);
    servidor.apagar();
    // 1.5F = 0x3FC00000 y 2.0F = 0x40000000 (IEEE-754, big endian)
    const Bytes esperado = {
            OP_SNAPSHOT,    0x00, 0x01,        // cant de jugadores
            0x00,           0x00, 0x00, 0x03,  // id
            0x3F,           0xC0, 0x00, 0x00,  // x
            0x40,           0x00, 0x00, 0x00,  // y
            BYTE_ABAJO,                        // direccion
            BYTE_VERDADERO,                    // se esta moviendo
            0x00,           0x00,              // cant de enemigos
            0x00,           0x00               // cant de items
    };
    EXPECT_EQ(skt.leer_todo(), esperado);
}
