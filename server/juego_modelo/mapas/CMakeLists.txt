target_sources(taller_server
    PRIVATE
    # .cpp files
    generador_nivel.cpp
    mapa.cpp
    mundo_mapa.cpp
    persistencia_mundo_mapa.cpp
    PUBLIC
    # .h files
    generador_nivel.h
    proyectil.h
    nivel_generado.h
    mapa.h
    mundo_mapa.h
    persistencia_mundo_mapa.h
    spawns.h
    tile.h
)