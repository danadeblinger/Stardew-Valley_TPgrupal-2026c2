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
    struct DecoracionVisual {
        SDL2pp::Texture* estatica;
        std::vector<SDL2pp::Texture>* animada; 
        SDL2pp::Rect destino_en_mundo;
    };

    SDL2pp::Renderer& renderizador;
    CatalogoTiles catalogo;
    std::map<std::string, SDL2pp::Texture> texturas; 
    MapaDatosDTO mapa;
    std::vector<SDL2pp::Texture*> texturas_suelo; 
    std::vector<SDL2pp::Texture*> texturas_detalles; 
    std::vector<DecoracionVisual> decoraciones;
    std::vector<DecoracionVisual> techos;
    std::map<std::uint32_t, std::vector<SDL2pp::Texture>> animadas;  // id deco y frames
    float tiempo;

    SDL2pp::Texture& obtener_textura(const std::string& ruta);
    SDL2pp::Texture& textura_de(const DecoracionVisual& decoracion);
    std::vector<SDL2pp::Texture*> resolver_suelos(const std::vector<std::uint32_t>& capa);
    std::vector<DecoracionVisual> resolver_decoraciones(const std::vector<std::uint32_t>& capa);
    void dibujar_tile_suelo(const std::vector<SDL2pp::Texture*>& capa, int columna, int fila, const SDL2pp::Point& camara);
    void dibujar_capa_decoracion(const std::vector<DecoracionVisual>& capa,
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