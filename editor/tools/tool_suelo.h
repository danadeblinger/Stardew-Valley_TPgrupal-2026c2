#ifndef TOOL_SUELO_H
#define TOOL_SUELO_H

#include "tool.h"

class ToolSuelo: public Tool {
private:

public:
    ToolSuelo();
    ToolSuelo(const ToolSuelo&) = delete;
    ToolSuelo& operator=(const ToolSuelo&) = delete;

    void accion_principal(int x, int y, MapaModelo& modelo) override;
    void accion_secundaria(int x, int y, MapaModelo& modelo) override;
};

#endif
