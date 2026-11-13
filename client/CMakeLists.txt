target_sources(taller_client
    PRIVATE
    cliente.cpp
    main.cpp
    pantalla_titulo.cpp
    pantalla_juego.cpp
    protocolo_cliente.cpp
    PUBLIC
    cliente.h
    pantalla.h
    pantalla_titulo.h
    pantalla_juego.h
    protocolo_cliente.h
)

add_subdirectory(sprites)
add_subdirectory(entrada)