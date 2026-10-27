#include "consola_servidor.h"

#include <iostream>

#include "common/common_constantes.h"

void ConsolaServidor::esperar_salida() const {
    char caracter = 0;
    while (std::cin.get(caracter) && caracter != TECLA_SALIDA_SERVER) {}
}
