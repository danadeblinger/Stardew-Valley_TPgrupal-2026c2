#include <variant>

#include <gtest/gtest.h>

#include "tests/fixtures.h"

TEST_F(ClienteYServidor, snapshot_con_jugador) {
    JugadorDTO jugador{};
    jugador.id = 3;
    jugador.mapa = "granja";
    jugador.x = 1.5F;
    jugador.y = 32.25F;
    jugador.dir = Direccion::ARRIBA;
    jugador.esta_moviendose = true;
    jugador.vida = 100;
    jugador.energia = 200;
    jugador.oro = 258;
    jugador.vida_maxima = 300;
    jugador.energia_maxima = 270;
    jugador.esta_inconsciente = true;
    jugador.esta_grave = true;

    JuegoSnapshot snapshot;
    snapshot.dia_actual = 7;
    snapshot.hora_actual = 9;
    snapshot.minuto_actual = 30;
    snapshot.jugadores.push_back(jugador);
    servidor.enviar_mensaje(snapshot);

    const auto recibido = cliente.recibir_mensaje();
    ASSERT_TRUE(recibido.has_value());

    const JuegoSnapshot& s = std::get<JuegoSnapshot>(*recibido);

    EXPECT_EQ(s.dia_actual, 7U);
    EXPECT_EQ(s.hora_actual, 9);
    EXPECT_EQ(s.minuto_actual, 30);
    ASSERT_EQ(s.jugadores.size(), 1U);
    EXPECT_EQ(s.jugadores[0].id, 3U);
    EXPECT_EQ(s.jugadores[0].mapa, "granja");
    EXPECT_FLOAT_EQ(s.jugadores[0].x, 1.5F);
    EXPECT_FLOAT_EQ(s.jugadores[0].y, 32.25F);
    EXPECT_EQ(s.jugadores[0].dir, Direccion::ARRIBA);
    EXPECT_TRUE(s.jugadores[0].esta_moviendose);
    EXPECT_EQ(s.jugadores[0].vida, 100);
    EXPECT_EQ(s.jugadores[0].energia, 200);
    EXPECT_EQ(s.jugadores[0].oro, 258U);
    EXPECT_EQ(s.jugadores[0].vida_maxima, 300);
    EXPECT_EQ(s.jugadores[0].energia_maxima, 270);
    EXPECT_TRUE(s.jugadores[0].esta_inconsciente);
    EXPECT_TRUE(s.jugadores[0].esta_grave);
}


TEST_F(ClienteYServidor, snapshot_con_enemigo) {
    EnemigoDTO enemigo{};
    enemigo.id = 7;
    enemigo.tipo = TipoEnemigo::ORCO;
    enemigo.x = 10.0F;
    enemigo.y = 20.0F;
    enemigo.dir = Direccion::IZQUIERDA;
    enemigo.esta_moviendose = true;
    enemigo.esta_caido = true;

    JuegoSnapshot snapshot;
    snapshot.enemigos.push_back(enemigo);
    servidor.enviar_mensaje(snapshot);
    const auto recibido = cliente.recibir_mensaje();

    ASSERT_TRUE(recibido.has_value());
    const JuegoSnapshot& s = std::get<JuegoSnapshot>(*recibido);
    ASSERT_EQ(s.enemigos.size(), 1U);
    EXPECT_EQ(s.enemigos[0].id, 7U);
    EXPECT_EQ(s.enemigos[0].tipo, TipoEnemigo::ORCO);
    EXPECT_FLOAT_EQ(s.enemigos[0].x, 10.0F);
    EXPECT_FLOAT_EQ(s.enemigos[0].y, 20.0F);
    EXPECT_EQ(s.enemigos[0].dir, Direccion::IZQUIERDA);
    EXPECT_TRUE(s.enemigos[0].esta_moviendose);
    EXPECT_TRUE(s.enemigos[0].esta_caido);
}

TEST_F(ClienteYServidor, snapshots_seguidos) {
    JugadorDTO jugador{};
    jugador.id = 1;
    jugador.dir = Direccion::ABAJO;

    EnemigoDTO enemigo{};
    enemigo.id = 8;
    enemigo.tipo = TipoEnemigo::ESQUELETO;
    enemigo.dir = Direccion::ARRIBA;

    JuegoSnapshot con_jugador;
    con_jugador.jugadores.push_back(jugador);
    JuegoSnapshot con_enemigo;
    con_enemigo.enemigos.push_back(enemigo);

    servidor.enviar_mensaje(con_jugador);
    servidor.enviar_mensaje(con_enemigo);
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
    ASSERT_EQ(s3.jugadores.size(), 1U);
    EXPECT_EQ(s3.jugadores[0].id, 1U);
}

TEST_F(SktYServidor, snapshot_vacio) {
    servidor.enviar_mensaje(JuegoSnapshot{});
    servidor.apagar();
    // SNAPSHOT | dia (4) | hora | minuto | jugadores (2) | enemigos (2) | proyectiles (2) |
    // animales (2)
    const Bytes esperado = {OP_SNAPSHOT, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00,        0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    EXPECT_EQ(skt.leer_todo(), esperado);
}

TEST_F(SktYServidor, snapshot_con_jugador) {
    JugadorDTO jugador{};
    jugador.id = 3;
    jugador.mapa = "granja";
    jugador.x = 1.5F;
    jugador.y = 2.0F;
    jugador.dir = Direccion::ABAJO;
    jugador.esta_moviendose = true;
    jugador.vida = 100;
    jugador.energia = 200;
    jugador.oro = 258;
    jugador.vida_maxima = 300;
    jugador.energia_maxima = 270;
    jugador.esta_inconsciente = false;

    JuegoSnapshot snapshot;
    snapshot.jugadores.push_back(jugador);
    servidor.enviar_mensaje(snapshot);
    servidor.apagar();

    const Bytes esperado = {
            OP_SNAPSHOT,    0x00, 0x00, 0x00, 0x00,                 // dia
            0x00,                                                   // hora
            0x00,                                                   // minuto
            0x00,           0x01,                                   // cant de jugadores
            0x00,           0x00, 0x00, 0x03,                       // id
            0x00,           0x00, 0x00, 0x96,                       // x
            0x00,           0x00, 0x00, 0xC8,                       // y
            0x00,           0x06, 'g',  'r',  'a',  'n', 'j', 'a',  // mapa ("granja")
            BYTE_ABAJO,                                             // direccion
            BYTE_VERDADERO,                                         // se esta moviendo
            0x00,           0x64,                                   // vida (100)
            0x00,           0xC8,                                   // energia (200)
            0x00,           0x00, 0x01, 0x02,                       // oro (258)
            0x01,           0x2C,                                   // vida max (300)
            0x01,           0x0E,                                   // energia max (270)
            BYTE_FALSO,                                             // inconsciente
            BYTE_FALSO,                                             // grave
            0x00,                                                   // estilo_pelo
            0x00,                                                   // color_remera
            0x00,                                                   // color_pantalon
            0x00,           0x00,                                   // cant de enemigos
            0x00,           0x00,                                   // cant de proyectiles
            0x00,           0x00                                    // cant de animales
    };

    EXPECT_EQ(skt.leer_todo(), esperado);
}
