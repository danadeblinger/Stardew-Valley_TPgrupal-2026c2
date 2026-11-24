target_sources(taller_client
    PRIVATE
    # .cpp files
    catalogo_sprites_jugador.cpp
    catalogo_sprites_enemigos.cpp
    enemigo_visual.cpp
    jugador_visual.cpp
    renderizador_enemigos.cpp
    renderizador_jugadores.cpp
    renderizador_animales.cpp
    PUBLIC
    # .h files
    catalogo_sprites_jugador.h
    catalogo_sprites_enemigos.h
    enemigo_visual.h
    jugador_visual.h
    renderizador_enemigos.h
    renderizador_jugadores.h
    renderizador_animales.h
)
