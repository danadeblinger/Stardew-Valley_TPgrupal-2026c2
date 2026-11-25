target_sources(taller_client
    PRIVATE
    # .cpp files
    pantalla_juego.cpp
    pantalla_qt.cpp
    pantalla_titulo.cpp
    pantalla_crear_partida.cpp
    pantalla_unirse_a_partida.cpp
    pantalla_cargar_partida.cpp
    PUBLIC
    # .h files
    pantalla_juego.h
    pantalla_qt.h
    pantalla_titulo.h
    pantalla_crear_partida.h
    pantalla_unirse_a_partida.h
    pantalla_cargar_partida.cpp
    QLabelConRatio.h
)
