target_sources(taller_server
    PRIVATE
    # .cpp files
    aceptador.cpp
    client_handler.cpp
    consola_servidor.cpp
    protocolo_servidor.cpp
    PUBLIC
    # .h files
    aceptador.h
    client_handler.h
    consola_servidor.h
    protocolo_servidor.h
)