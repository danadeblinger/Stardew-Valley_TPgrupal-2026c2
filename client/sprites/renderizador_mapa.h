#ifndef RENDERIZADOR_MAPA_H
#define RENDERIZADOR_MAPA_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/catalogo_tiles.h"
#include "common/common_dtos.h"

// Dibuja las tres capas del mapa (la del suelo, decoracion, techo) usando el catalogo de tiles.
// No decide nada del juego, solo traduce ids a imagenes y las ubica en la pantalla
class RenderizadorMapa {
private:
    static constexpr int LADO_TILE = TAMANIO_TILE * ESCALA_MUNDO;
    static constexpr int FRAMES_DECORACION = 4;
    static constexpr float DURACION_FRAME_DECORACION = 0.15F;

    SDL2pp::Renderer& renderizador;
    CatalogoTiles catalogo;
    std::map<std::string, SDL2pp::Texture> texturas;  // la clave es la ruta de la imagen
    MapaDatosDTO mapa;
    std::map<std::uint32_t, std::vector<SDL2pp::Texture>> animadas;  // id deco y frames
    float tiempo;

    SDL2pp::Texture& obtener_textura(const std::string& ruta);
    SDL2pp::Texture& textura_decoracion(std::uint32_t id, const InfoTile& info);
    void precargar_suelos(const std::vector<std::uint32_t>& capa);
    void precargar_decoraciones(const std::vector<std::uint32_t>& capa);
    void dibujar_tile_suelo(const std::vector<std::uint32_t>& capa, int columna, int fila, const SDL2pp::Point& camara);
    void dibujar_capa_decoracion(const std::vector<std::uint32_t>& capa,
                                 const SDL2pp::Point& camara);
    void cargar_decoraciones_animadas();

public:
    explicit RenderizadorMapa(SDL2pp::Renderer& renderizador);

    RenderizadorMapa(const RenderizadorMapa&) = delete;
    RenderizadorMapa& operator=(const RenderizadorMapa&) = delete;

    void establecer_mapa(const MapaDatosDTO& nuevo);
    SDL2pp::Point tamanio_en_pixeles() const;

    // implemento la camara, que sería la esquina superior izquierda de lo que se ve, en pixeles del
    // mundo
    void dibujar_suelo(const SDL2pp::Point& camara);
    void dibujar_decoracion(const SDL2pp::Point& camara);
    void dibujar_techo(const SDL2pp::Point& camara);
    
    void avanzar(float segundos);
};

#endif