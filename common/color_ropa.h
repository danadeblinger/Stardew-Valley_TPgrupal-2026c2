#ifndef COLOR_ROPA_H
#define COLOR_ROPA_H

#include <algorithm>
#include <cstdint>

constexpr std::uint8_t CANTIDAD_COLORES_ROPA = 7;

// Color de la ropa del personaje. El 0 es el color original del sprite
struct ColorRopa {
    std::uint8_t remera = 0;
    std::uint8_t pantalon = 0;

    static std::uint8_t validar(unsigned color) {
        return color < CANTIDAD_COLORES_ROPA ? static_cast<std::uint8_t>(color) : 0;
    }
};

namespace paleta_ropa {

struct Rgb {
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
};

// La posicion 0 es el original, no se repinta
constexpr Rgb REMERAS[CANTIDAD_COLORES_ROPA] = {
        {233, 50, 69},  {60, 125, 225},  {65, 170, 80}, {235, 190, 50},
        {145, 85, 195}, {225, 225, 232}, {70, 70, 80}};
constexpr Rgb PANTALONES[CANTIDAD_COLORES_ROPA] = {
        {55, 68, 100},   {125, 82, 50}, {52, 50, 58},  {70, 108, 58},
        {128, 128, 140}, {128, 40, 58}, {190, 160, 110}};

constexpr const char* NOMBRES_REMERA[CANTIDAD_COLORES_ROPA] = {
        "Roja", "Azul", "Verde", "Amarilla", "Violeta", "Blanca", "Negra"};
constexpr const char* NOMBRES_PANTALON[CANTIDAD_COLORES_ROPA] = {
        "Azul", "Marrón", "Negro", "Verde", "Gris", "Bordó", "Beige"};

// Brillo del tono principal de cada prenda en el sprite original
constexpr int BRILLO_REMERA = 233;
constexpr int BRILLO_PANTALON = 100;

// Cambia el color de un pixel conservando su sombra
inline void pintar(std::uint8_t& r, std::uint8_t& g, std::uint8_t& b, const Rgb& color,
                   int brillo_base) {
    const int brillo = std::max({r, g, b});
    const auto canal = [brillo, brillo_base](int valor) {
        return static_cast<std::uint8_t>(std::min(255, valor * brillo / brillo_base));
    };
    r = canal(color.r);
    g = canal(color.g);
    b = canal(color.b);
}

// Recibe un pixel de la capa "base" y lo repinta si es remera o pantalon
inline void recolorear(std::uint8_t& r, std::uint8_t& g, std::uint8_t& b,
                       const ColorRopa& ropa) {
    const bool es_remera = r >= 150 && g <= 70 && b <= 90;
    const bool es_pantalon = r <= 70 && g >= 35 && b >= 60 && b - r >= 25;
    if (es_remera && ropa.remera != 0) {
        pintar(r, g, b, REMERAS[ColorRopa::validar(ropa.remera)], BRILLO_REMERA);
    } else if (es_pantalon && ropa.pantalon != 0) {
        pintar(r, g, b, PANTALONES[ColorRopa::validar(ropa.pantalon)], BRILLO_PANTALON);
    }
}

}  // namespace paleta_ropa

#endif
