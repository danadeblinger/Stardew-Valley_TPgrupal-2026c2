#ifndef DIALOGO_MUNDOS_H
#define DIALOGO_MUNDOS_H

#include <QWidget>
#include <optional>
#include <string>

#include "gestor_mundos.h"

struct EleccionMundo {
    enum class Accion { NADA, ABRIR, NUEVO };
    Accion accion = Accion::NADA;
    std::string nombre;  // solo si accion es ABRIR
};

struct DatosNuevoMundo {
    std::string nombre;
    std::string copiar_de;  // vacio: se crea en blanco
};

// Lista los mundos que hay, dice si cada uno es valido y deja abrirlos, crear uno o eliminarlos
EleccionMundo elegir_mundo(QWidget* padre, const GestorMundos& gestor);

// Pide el nombre del mundo nuevo y si se crea en blanco o copiando uno existente
std::optional<DatosNuevoMundo> pedir_nuevo_mundo(QWidget* padre, const GestorMundos& gestor);

#endif
