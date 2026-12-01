target_sources(taller_editor
    PRIVATE
    # .cpp files
    editor.cpp
    main.cpp
    mapa_vista.cpp
    gestor_archivo_mapa.cpp
    cache_imagenes.cpp
    selector.cpp
    PUBLIC
    # .h files
    editor.h
    mapa_vista.h
    gestor_archivo_mapa.h
    definiciones_de_mapa.h
    cache_imagenes.h
    selector.h
)

add_subdirectory(tools)
add_subdirectory(items_graficos)