#ifndef RELOJ_H
#define RELOJ_H

#include <cstdint>

#include "common/common_constantes.h"

class Reloj {
private:
    uint32_t duracion_dia;
    float tiempo_dia;
    uint32_t dia;
    bool detenido;

public:
    explicit Reloj(float minutos_por_dia);

    void actualizar(float delta_time);

    void detener();
    void empezar_nuevo_dia();
    uint32_t get_dia() const;
    uint8_t get_hora() const;
    bool esta_detenido() const;  // Es fin de dia

    uint8_t get_minuto() const;

    void establecer_dia(uint32_t dia); 
    Reloj(const Reloj&) = delete;
    Reloj& operator=(const Reloj&) = delete;

    ~Reloj() = default;
};

#endif
