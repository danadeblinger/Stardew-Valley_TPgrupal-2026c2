target_sources(taller_server
    PRIVATE
    # .cpp files
    comandos/comandos_juego.cpp
    game_loop.cpp
    partida.cpp
    PUBLIC
    # .h files
    comandos/comando.h
    comandos/comandos_juego.h
    game_loop.h
    partida.h
)