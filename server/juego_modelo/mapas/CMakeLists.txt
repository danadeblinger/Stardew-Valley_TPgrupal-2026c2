target_sources(taller_server
    PRIVATE
    # .cpp files
    generador_nivel.cpp
    mapa.cpp
    mundo_mapa.cpp
    persistencia_mundo_mapa.cpp
    gestores/gestor_combate.cpp
    gestores/gestor_granja.cpp
    creacion_interactuables.cpp
    PUBLIC
    # .h files
    avance_pelea.h
    generador_nivel.h
    proyectil.h
    nivel_generado.h
    mapa.h
    mundo_mapa.h
    persistencia_mundo_mapa.h
    gestores/gestor_combate.h
    gestores/gestor_granja.h
    creacion_interactuables.h
    spawns.h
    tile.h
)