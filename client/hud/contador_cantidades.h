#ifndef CONTADOR_CANTIDADES_H
#define CONTADOR_CANTIDADES_H

#include <cstdint>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

// Muestra la cant de un casillero apilado con items
class ContadorCantidades {
private:
    SDL2pp::Renderer& renderizador;
    std::vector<SDL2pp::Texture> numeros;  // el indice es la cant

public:
    explicit ContadorCantidades(SDL2pp::Renderer& renderizador);

    ContadorCantidades(const ContadorCantidades&) = delete;
    ContadorCantidades& operator=(const ContadorCantidades&) = delete;

    // dibujo el núm a la derecha abajo
    void dibujar(std::uint8_t cantidad, int derecha, int abajo);
};

#endif
