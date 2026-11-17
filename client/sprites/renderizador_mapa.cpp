#include "renderizador_mapa.h"

#include <algorithm>
#include <stdexcept>

RenderizadorMapa::RenderizadorMapa(SDL2pp::Renderer& renderizador):
        renderizador(renderizador), catalogo(), texturas(), mapa() {}

SDL2pp::Texture& RenderizadorMapa::obtener_textura(const std::string& ruta) {
    auto it = texturas.find(ruta);
    if (it == texturas.end()) {
        it = texturas.try_emplace(ruta, renderizador, ruta).first;
    }
    return it->second;
}

void RenderizadorMapa::precargar_suelos(const std::vector<std::uint32_t>& capa) {
    for (const std::uint32_t id: capa) {
        if (id != 0) {
            obtener_textura(catalogo.get_suelo(id).imagen);
        }
    }
}

void RenderizadorMapa::precargar_decoraciones(const std::vector<std::uint32_t>& capa) {
    for (const std::uint32_t id: capa) {
        if (id != 0) {
            obtener_textura(catalogo.get_decoracion(id).imagen);
        }
    }
}

void RenderizadorMapa::establecer_mapa(const MapaDatosDTO& nuevo) {
    const std::size_t cantidad = static_cast<std::size_t>(nuevo.ancho_tiles) * nuevo.alto_tiles;
    if (nuevo.suelo.size() != cantidad || nuevo.suelo_detalles.size() != cantidad ||
        nuevo.decoracion.size() != cantidad || nuevo.techo.size() != cantidad) {
        throw std::invalid_argument("El mapa recibido tiene capas con tamanio incorrecto");
    }
    mapa = nuevo;
    // Se cargan todas las imagenes y si falta alguna falla al entrar y no en medio del juego
    precargar_suelos(mapa.suelo);
    precargar_suelos(mapa.suelo_detalles);
    precargar_decoraciones(mapa.decoracion);
    precargar_decoraciones(mapa.techo);
}

SDL2pp::Point RenderizadorMapa::tamanio_en_pixeles() const {
    return SDL2pp::Point(mapa.ancho_tiles * LADO_TILE, mapa.alto_tiles * LADO_TILE);
}

void RenderizadorMapa::dibujar_tile_suelo(const std::vector<std::uint32_t>& capa, int columna,
    int fila, const SDL2pp::Point& camara) {
    const std::size_t indice = static_cast<std::size_t>(fila) * mapa.ancho_tiles + columna;
    const std::uint32_t id = capa[indice];
    if (id == 0) {
        return;  // 0 = sin tile
    }
    SDL2pp::Texture& imagen = obtener_textura(catalogo.get_suelo(id).imagen);
    const SDL2pp::Rect destino(columna * LADO_TILE - camara.x, fila * LADO_TILE - camara.y,
                               LADO_TILE, LADO_TILE);
    renderizador.Copy(imagen, SDL2pp::NullOpt, destino);
}

// Solo se va a recorrer los tiles que entran en la ventana
void RenderizadorMapa::dibujar_suelo(const SDL2pp::Point& camara) {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const int columna_inicial = std::max(0, camara.x / LADO_TILE);
    const int fila_inicial = std::max(0, camara.y / LADO_TILE);
    const int columna_final =
            std::min<int>(mapa.ancho_tiles, (camara.x + ventana.x) / LADO_TILE + 1);
    const int fila_final = std::min<int>(mapa.alto_tiles, (camara.y + ventana.y) / LADO_TILE + 1);
    for (int fila = fila_inicial; fila < fila_final; ++fila) {
        for (int columna = columna_inicial; columna < columna_final; ++columna) {
            dibujar_tile_suelo(mapa.suelo, columna, fila, camara);
            dibujar_tile_suelo(mapa.suelo_detalles, columna, fila, camara);
        }
    }
}

// La imagen de una decoracion puede ocupar varios tiles y arrancar desplazada del tile
// donde esta su id (ancho_tile, alto_tile, offset_x, offset_y) asi marcamos colisiones
void RenderizadorMapa::dibujar_capa_decoracion(const std::vector<std::uint32_t>& capa,
                                               const SDL2pp::Point& camara) {
    for (std::size_t i = 0; i < capa.size(); ++i) {
        if (capa[i] == 0) {
            continue;
        }
        const InfoTile& info = catalogo.get_decoracion(capa[i]);
        const int columna = static_cast<int>(i % mapa.ancho_tiles) + info.offset_x;
        const int fila = static_cast<int>(i / mapa.ancho_tiles) + info.offset_y;
        const SDL2pp::Rect destino(columna * LADO_TILE - camara.x, fila * LADO_TILE - camara.y,
                                   info.ancho_tile * LADO_TILE, info.alto_tile * LADO_TILE);
        renderizador.Copy(obtener_textura(info.imagen), SDL2pp::NullOpt, destino);
    }
}

void RenderizadorMapa::dibujar_decoracion(const SDL2pp::Point& camara) {
    dibujar_capa_decoracion(mapa.decoracion, camara);
}

void RenderizadorMapa::dibujar_techo(const SDL2pp::Point& camara) {
    dibujar_capa_decoracion(mapa.techo, camara);
}
