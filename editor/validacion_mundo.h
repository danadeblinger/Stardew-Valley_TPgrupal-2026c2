#ifndef VALIDACION_MUNDO_H
#define VALIDACION_MUNDO_H

#include <string>
#include <vector>

#include "definiciones_de_mapa.h"
#include "mundo.h"

// Devuelve los problemas que impiden que el servidor ofrezca el mundo para crear una partida.
// Son las mismas reglas con las que el servidor descarta un mundo al arrancar (ValidadorMundo).
// Si la lista esta vacia el mundo es valido.
std::vector<std::string> validar_mundo(const Mundo& mundo,
                                       int camas_minimas = CAMAS_MINIMAS_MUNDO);

#endif
