#ifndef MAPA_VISTA_H
#define MAPA_VISTA_H

#include <optional>

#include "mapa_modelo.h"
#include "editor/tools/tool.h"

class MapaVista {
private:
    MapaModelo& mapa_modelo;
    std::optional<Tool> tool_actual;
public:
    MapaVista();
    MapaVista(const MapaVista&) = delete;
    MapaVista& operator=(const MapaVista&) = delete;
};

#endif
