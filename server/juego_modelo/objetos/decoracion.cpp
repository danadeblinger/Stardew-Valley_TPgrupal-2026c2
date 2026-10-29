#include "decoracion.h"

Decoracion::Decoracion(TipoObjeto tipo, uint16_t precio_compra):
        Objeto(tipo, precio_compra, 0), colocada(false) {}

bool Decoracion::puede_venderse() const { return false; }

bool Decoracion::puede_regalarse() const { return true; }
bool Decoracion::esta_colocada() const { return colocada; }

void Decoracion::colocar() { colocada = true; }

void Decoracion::descolocar() { colocada = false; }
