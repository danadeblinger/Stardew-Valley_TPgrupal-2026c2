#include "animacion.h"

#include <algorithm>
#include <stdexcept>

Animacion::Animacion(): tiempo(0) {}

void Animacion::reiniciar() { tiempo = 0; }

void Animacion::avanzar(float segundos) { tiempo += segundos; }

int Animacion::frame(int cantidad_frames, float duracion_frame, bool repetir) const {
    if (cantidad_frames <= 0) {
        throw std::invalid_argument("La animacion necesita al menos un frame");
    }
    const int transcurridos = static_cast<int>(tiempo / duracion_frame);
    if (repetir) {
        return transcurridos % cantidad_frames;
    }
    return std::min(transcurridos, cantidad_frames - 1);
}

bool Animacion::termino(int cantidad_frames, float duracion_frame) const {
    return tiempo >= cantidad_frames * duracion_frame;
}
