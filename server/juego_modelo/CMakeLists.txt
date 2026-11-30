target_sources(taller_server
    PRIVATE
    juego.cpp
    resultado_accion_cliente.cpp
    PUBLIC
    envio_resultado.h
    juego.h
    resultado_accion_cliente.h
)

add_subdirectory(utiles)
add_subdirectory(entidades)
add_subdirectory(herramientas)
add_subdirectory(interactuables)
add_subdirectory(mapas)
add_subdirectory(progreso)
add_subdirectory(gestores_juego)