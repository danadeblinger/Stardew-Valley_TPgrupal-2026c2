#ifndef BARRA_H
#define BARRA_H

#include <cstdint>

// Representa la barra de vida y energia

class Barra {
private:
    uint16_t actual;
    uint16_t maximo;

public:
    explicit Barra(uint16_t maximo);

    uint16_t get_actual() const;
    uint16_t get_maximo() const;

    bool esta_vacia() const;

    // true si actual * proporcion <= maximo. Sirve para "poca energia" y "vida grave"
    bool esta_baja(uint32_t proporcion) const;

    // Suma cantidad, pero nunca pasa del maximo
    void agregar(uint32_t cantidad);

    // Resta cantidad, pero nunca baja de 0 
    void quitar(uint32_t cantidad);

    // actual = maximo 
    void llenar();

    // actual = maximo / divisor.
    void llenar_parcial(uint32_t divisor);

    void aumentar_maximo(uint32_t porcentaje, uint32_t divisor);


    void establecer(uint32_t valor);
};

#endif