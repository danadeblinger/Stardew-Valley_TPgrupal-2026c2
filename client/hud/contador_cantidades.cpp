#include "contador_cantidades.h"

#include <string>

#include "common/common_constantes.h"

ContadorCantidades::ContadorCantidades(SDL2pp::Renderer& renderizador): renderizador(renderizador) {

    SDL2pp::Font fuente(RUTA_FUENTE, INVENTARIO_TAMANIO_FUENTE);

    const SDL2pp::Color blanco(COLOR_BLANCO.r, COLOR_BLANCO.g, COLOR_BLANCO.b, ALPHA_OPACO);

    numeros.reserve(APILAMIENTO_MAXIMO + 1);

    for (int cantidad = 0; cantidad <= APILAMIENTO_MAXIMO; ++cantidad) {
        numeros.emplace_back(renderizador,
                             fuente.RenderText_Blended(std::to_string(cantidad), blanco));
    }
}

void ContadorCantidades::dibujar(std::uint8_t cantidad, int derecha, int abajo) {
    SDL2pp::Texture& numero = numeros.at(cantidad);
    const SDL2pp::Point tamanio = numero.GetSize();
    renderizador.Copy(numero, SDL2pp::NullOpt,
                      SDL2pp::Rect(derecha - tamanio.x, abajo - tamanio.y, tamanio.x, tamanio.y));
}
