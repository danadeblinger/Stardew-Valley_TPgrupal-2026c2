target_sources(taller_common
    PRIVATE
    # .cpp files
    common_liberror.cpp
    common_protocol.cpp
    common_queue.cpp
    common_resolver.cpp
    common_resolvererror.cpp
    common_socket.cpp
    PUBLIC
    # .h files
    common_constants.h
    common_dtos.h
    common_liberror.h
    common_protocol.h
    common_queue.h
    common_resolver.h
    common_resolvererror.h
    common_socket.h
    common_thread.h
    )
