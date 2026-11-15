#include "reloj.h"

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

    return hora % 24;
}
