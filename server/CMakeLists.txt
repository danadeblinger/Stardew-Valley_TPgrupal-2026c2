target_sources(taller_server
    PRIVATE
    # .cpp files
    main.cpp
    servidor.cpp
    PUBLIC
    # .h files
    servidor.h
)

add_subdirectory(lobby)
add_subdirectory(red)