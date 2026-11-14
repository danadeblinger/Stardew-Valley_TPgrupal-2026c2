target_sources(taller_common
    PRIVATE
    # .cpp files
    common_liberror.cpp
    common_protocolo.cpp
    common_resolver.cpp
    common_resolvererror.cpp
    common_socket.cpp
    catalogo_tiles.cpp
    posicion.cpp
    PUBLIC
    # .h files
    common_constantes.h
    common_direccion.h
    common_opcodes_protocolo.h
    common_dtos.h
    common_liberror.h
    common_mensajes.h
    common_protocolo.h
    common_queue.h
    common_resolver.h
    common_resolvererror.h
    common_socket.h
    common_thread.h
    catalogo_tiles.h
    posicion.h
    )
