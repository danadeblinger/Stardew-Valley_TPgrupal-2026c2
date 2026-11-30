#include "reloj.h"

#include <cmath>

Reloj::Reloj(float minutos_por_dia):
        duracion_dia(static_cast<uint32_t>(minutos_por_dia * SEGUNDOS_POR_MIN)),
        tiempo_dia(0),
        dia(1),
        detenido(false) {}

void Reloj::actualizar(float delta_time) {
    if (!detenido) {
        tiempo_dia += delta_time;
        if (tiempo_dia >= duracion_dia) {
            tiempo_dia = static_cast<float>(duracion_dia);
            detenido = true;
        }
    }
}
void Reloj::detener() { detenido = true; }

void Reloj::empezar_nuevo_dia() {
    tiempo_dia = 0;
    detenido = false;
    dia++;
}

bool Reloj::esta_detenido() const { return detenido; }

uint32_t Reloj::get_dia() const { return dia; }

uint8_t Reloj::get_hora() const {
    float segundos_por_hora = static_cast<float>(duracion_dia) / HORAS_POR_DIA;
    float horas_transcurridas = tiempo_dia / segundos_por_hora;
    uint8_t hora = HORA_INICIO_DIA + static_cast<uint8_t>(horas_transcurridas);

    return hora % HORAS_EN_UN_DIA;
}

uint8_t Reloj::get_minuto() const {
    const float segundos_por_hora = static_cast<float>(duracion_dia) / HORAS_POR_DIA;
    const float horas_transcurridas = tiempo_dia / segundos_por_hora;
    const float fraccion = horas_transcurridas - std::floor(horas_transcurridas);
    const int minutos = static_cast<int>(fraccion * MINUTOS_POR_HORA);
    return static_cast<uint8_t>((minutos / PASO_MINUTOS_RELOJ) * PASO_MINUTOS_RELOJ);
}

void Reloj::establecer_dia(uint32_t nuevo_dia) {
    dia = nuevo_dia;
}