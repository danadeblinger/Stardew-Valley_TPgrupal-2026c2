#ifndef RANDOM_GENERATOR_H
#define RANDOM_GENERATOR_H

#include <random>
#include <algorithm>
#include <vector>

#include "common/common_constantes.h"
class RNG {
private:
    std::random_device rd;
    std::mt19937 generador;

public:
    RNG();

    int obtener_entre(int min, int max);

    bool evaluar_probabilidad(int porcentaje);
    void mezclar(std::vector<TipoObjeto>& elementos);
};

#endif
