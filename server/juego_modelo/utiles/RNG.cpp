#include "RNG.h"

RNG::RNG(): generador(rd()) {}

int RNG::obtener_entre(int min, int max) {
    std::uniform_int_distribution<int> distribucion(min, max);
    return distribucion(generador);
}

bool RNG::evaluar_probabilidad(int porcentaje) {
    int tirada = obtener_entre(0, 99);
    return tirada < porcentaje;
}

void RNG::mezclar(std::vector<TipoObjeto>& elementos) {
    std::shuffle(elementos.begin(), elementos.end(), generador);
}
