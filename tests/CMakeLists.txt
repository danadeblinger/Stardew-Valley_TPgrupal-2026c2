target_sources(taller_tests
    PRIVATE
        # .cpp files
        extremo_skt.cpp
        test_crear_partida.cpp
        test_unirse.cpp
        test_listar.cpp
        test_mundos.cpp
        test_movimiento.cpp
        test_snapshot.cpp
        test_jugador_creado.cpp
        test_errores.cpp
        test_dormir.cpp
        test_comercio_y_cheats.cpp
        test_interaccion.cpp
        ../client/protocolo_cliente.cpp
        ../server/red/protocolo_servidor.cpp
    PUBLIC
        # .h files
        constantes_test.h
        extremo_skt.h
        fixtures.h
)