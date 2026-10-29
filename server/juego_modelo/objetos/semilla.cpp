#include "semilla.h"


Semilla::Semilla(TipoObjeto tipo, uint16_t precio_compra): Objeto(tipo, precio_compra, 0) {}

bool Semilla::puede_venderse() const { return false; }

bool Semilla::puede_regalarse() const { return true; }

Semilla::~Semilla() {}
