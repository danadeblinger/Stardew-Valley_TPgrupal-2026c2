target_sources(taller_server
    PRIVATE
    casillero.cpp
    hitbox.cpp
    inventario.cpp
    jugador.cpp
    personaje.cpp
    barra.cpp
    PUBLIC
    casillero.h
    hitbox.h
    inventario.h
    jugador.h
    personaje.h
    barra.h
)

add_subdirectory(enemigos)
