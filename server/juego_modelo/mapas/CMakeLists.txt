target_sources(taller_server
    PRIVATE
    mundo_mapa.cpp
    PUBLIC
    mundo_mapa.h
)

add_subdirectory(estructura)
add_subdirectory(caverna)
add_subdirectory(gestores)
add_subdirectory(objetos)
