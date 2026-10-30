target_sources(taller_server
    PRIVATE
    # .cpp files
    mapas/mapa.cpp
    main.cpp
    juego_modelo/entidad.cpp
    juego_modelo/hitbox.cpp
    juego_modelo/jugador.cpp
    juego_modelo/juego.cpp
    servidor.cpp
    PUBLIC
    # .h files
    mapas/mapa.h
    mapas/tile.h
    juego_modelo/entidad.h
    juego_modelo/hitbox.h
    juego_modelo/jugador.h
    juego_modelo/juego.h
    servidor.h
)

add_subdirectory(lobby)
add_subdirectory(partida)
add_subdirectory(red)
