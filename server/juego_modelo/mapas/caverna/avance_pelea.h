#ifndef AVANCE_PELEA_H
#define AVANCE_PELEA_H

#include <cstddef>
#include <cstdint>

// Aviso de que un requisito del set de pelea llego a un valor en una cueva
struct AvancePelea {
    std::size_t indice_requisito;
    std::uint32_t valor;
};
#endif

