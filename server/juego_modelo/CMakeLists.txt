target_sources(taller_server
    PRIVATE
    # .cpp files
    mapas/mapa.cpp
    personaje.cpp
    gestor_mapas.cpp
    hitbox.cpp
    inventario.cpp
    juego.cpp
    jugador.cpp
    lector_mapa.cpp
    registro_objetos.cpp
    resultado_mensaje_cliente.cpp
    PUBLIC
    # .h files
    mapas/mapa.h
    casillero.h
    personaje.h
    envio_resultado.h
    gestor_mapas.h
    hitbox.h
    inventario.h
    juego.h
    jugador.h
    lector_mapa.h
    registro_objetos.h
    resultado_mensaje_cliente.h
)

