target_sources(taller_server
    PRIVATE
    # .cpp files
    generador_nivel.cpp
    mapa.cpp
    mundo_mapa.cpp
    PUBLIC
    # .h files
    avance_pelea.h
    generador_nivel.h
    proyectil.h
    nivel_generado.h
    mapa.h
    mundo_mapa.h
    spawns.h
    tile.h
)