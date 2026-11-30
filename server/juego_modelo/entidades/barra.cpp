#include "barra.h"

#include <algorithm>

Barra::Barra(uint16_t maximo): actual(maximo), maximo(maximo) {}

uint16_t Barra::get_actual() const { return actual; }

uint16_t Barra::get_maximo() const { return maximo; }

bool Barra::esta_vacia() const { return actual == 0; }

bool Barra::esta_baja(uint32_t proporcion) const {
    return static_cast<uint32_t>(actual) * proporcion <= maximo;
}

void Barra::agregar(uint32_t cantidad) {
    const uint32_t falta = maximo - actual;
    actual = (cantidad >= falta) ? maximo : static_cast<uint16_t>(actual + cantidad);
}

void Barra::quitar(uint32_t cantidad) {
    actual = (cantidad >= actual) ? 0 : static_cast<uint16_t>(actual - cantidad);
}

void Barra::llenar() { actual = maximo; }

void Barra::llenar_parcial(uint32_t divisor) {
    actual = static_cast<uint16_t>(maximo / divisor);
}

void Barra::aumentar_maximo(uint32_t porcentaje, uint32_t divisor) {
    const uint32_t extra = static_cast<uint32_t>(maximo) * porcentaje / divisor;
    maximo = static_cast<uint16_t>(maximo + extra);
    actual = static_cast<uint16_t>(actual + extra);
}

void Barra::establecer(uint32_t valor) {
    actual = static_cast<uint16_t>(std::min<uint32_t>(valor, maximo));
}