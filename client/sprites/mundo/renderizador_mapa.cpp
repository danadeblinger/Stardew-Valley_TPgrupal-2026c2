#include "renderizador_mapa.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "common/common_constantes.h"

RenderizadorMapa::RenderizadorMapa(SDL2pp::Renderer& renderizador):
        renderizador(renderizador), catalogo(), texturas(), mapa(), animadas(), tiempo(0) {
    cargar_decoraciones_animadas();
}

// Para animar otra decoración agregar una linea con el id y el prefijo de sus frames
void RenderizadorMapa::cargar_decoraciones_animadas() {
    const std::pair<std::uint32_t, const char*> prefijos[] = {
            {ID_DECO_BANDERA, PREFIJO_ANIM_BANDERA},
            {ID_DECO_ANTORCHA_LATERAL, PREFIJO_ANIM_ANTORCHA_LATERAL},
            {ID_DECO_ANTORCHA_A, PREFIJO_ANIM_ANTORCHA},
            {ID_DECO_ANTORCHA_B, PREFIJO_ANIM_ANTORCHA},
    };

    for (const auto& [id, prefijo]: prefijos) {
        std::vector<SDL2pp::Texture>& frames = animadas[id];
        for (int i = 1; i <= FRAMES_POR_ANIMACION; ++i) {
            frames.emplace_back(renderizador,
                                std::string(RUTA_ITEMS) + prefijo + std::to_string(i) + ".png");
        }
    }
}

void RenderizadorMapa::avanzar(float segundos) { tiempo += segundos; }

// "cache" de texturas, busca la ruta de la img en el mapa
SDL2pp::Texture& RenderizadorMapa::obtener_textura(const std::string& ruta) {
    auto it = texturas.find(ruta);
    if (it == texturas.end()) {
        it = texturas.try_emplace(ruta, renderizador, ruta).first;
    }
    return it->second;
}

SDL2pp::Point RenderizadorMapa::tamanio_en_pixeles() const {
    return SDL2pp::Point(mapa.ancho_tiles * LADO_TILE, mapa.alto_tiles * LADO_TILE);
}

// determina que textura se usa para un elem de decoracion
SDL2pp::Texture& RenderizadorMapa::textura_de(const DecoracionVisual& decoracion) {
    if (decoracion.animada == nullptr) {
        return *decoracion.estatica;
    }
    const int frame = static_cast<int>(tiempo / DURACION_FRAME_DECORACION) % FRAMES_POR_ANIMACION;
    return (*decoracion.animada)[frame];
}

std::vector<SDL2pp::Texture*> RenderizadorMapa::resolver_suelos(
        const std::vector<std::uint32_t>& capa) {
    std::vector<SDL2pp::Texture*> resueltas;
    resueltas.reserve(capa.size());
    for (const std::uint32_t id: capa) {
        if (id == ID_SIN_TILE) {
            resueltas.push_back(nullptr);
        } else {
            resueltas.push_back(&obtener_textura(catalogo.get_suelo(id).imagen));
        }
    }
    return resueltas;
}

// Un objde deco puede medir varios tiles o tenes desplazamientos
std::vector<RenderizadorMapa::DecoracionVisual> RenderizadorMapa::resolver_decoraciones(
        const std::vector<std::uint32_t>& capa) {
    std::vector<DecoracionVisual> resueltas;
    for (std::size_t i = 0; i < capa.size(); ++i) {
        if (capa[i] == ID_SIN_TILE) {
            continue;
        }
        // ajusto con el offset
        const InfoTile& info = catalogo.get_decoracion(capa[i]);
        const int columna = static_cast<int>(i % mapa.ancho_tiles) + info.offset_x;
        const int fila = static_cast<int>(i / mapa.ancho_tiles) + info.offset_y;

        const SDL2pp::Rect destino(columna * LADO_TILE, fila * LADO_TILE,
                                   info.ancho_tile * LADO_TILE, info.alto_tile * LADO_TILE);

        const auto animada = animadas.find(capa[i]);

        if (animada == animadas.end()) {
            resueltas.push_back(DecoracionVisual{&obtener_textura(info.imagen), nullptr, destino});
        } else {
            resueltas.push_back(DecoracionVisual{nullptr, &animada->second, destino});
        }
    }
    return resueltas;
}

void RenderizadorMapa::establecer_mapa(const MapaDatosDTO& nuevo) {
    const std::size_t cantidad = static_cast<std::size_t>(nuevo.ancho_tiles) * nuevo.alto_tiles;
    if (nuevo.suelo.size() != cantidad || nuevo.suelo_detalles.size() != cantidad ||
        nuevo.decoracion.size() != cantidad || nuevo.techo.size() != cantidad) {
        throw std::invalid_argument("El mapa recibido tiene capas con tamanio incorrecto");
    }
    mapa = nuevo;

    texturas_suelo = resolver_suelos(mapa.suelo);
    texturas_detalles = resolver_suelos(mapa.suelo_detalles);
    decoraciones = resolver_decoraciones(mapa.decoracion);
    techos = resolver_decoraciones(mapa.techo);
}

void RenderizadorMapa::dibujar_tile_suelo(const std::vector<SDL2pp::Texture*>& capa, int columna,
                                          int fila, const SDL2pp::Point& camara) {
    // calculo del indice para encontrar latextura almacenada en esa pos del vector
    SDL2pp::Texture* imagen = capa[static_cast<std::size_t>(fila) * mapa.ancho_tiles + columna];
    if (imagen == nullptr) {
        return;
    }

    const SDL2pp::Rect destino(columna * LADO_TILE - camara.x, fila * LADO_TILE - camara.y,
                               LADO_TILE, LADO_TILE);
    renderizador.Copy(*imagen, SDL2pp::NullOpt, destino);
}

// Solo se recorren los tiles que entran en la ventana (offset de la camara)
void RenderizadorMapa::dibujar_suelo(const SDL2pp::Point& camara) {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();

    // calculo que filas y col son visibles con la cámara
    const int columna_inicial = std::max(0, camara.x / LADO_TILE);
    const int fila_inicial = std::max(0, camara.y / LADO_TILE);
    const int columna_final =
            std::min<int>(mapa.ancho_tiles, (camara.x + ventana.x) / LADO_TILE + 1);
    const int fila_final = std::min<int>(mapa.alto_tiles, (camara.y + ventana.y) / LADO_TILE + 1);

    // dibujo solo los tiles que entran en la ventana visible
    for (int fila = fila_inicial; fila < fila_final; ++fila) {
        for (int columna = columna_inicial; columna < columna_final; ++columna) {
            dibujar_tile_suelo(texturas_suelo, columna, fila, camara);  // base del terreno
            dibujar_tile_suelo(texturas_detalles, columna, fila,
                               camara);  // superpuesta (pasto, tierra, agua)
        }
    }
}

// Se descartan las decoraciones que quedan fuera de la ventana
void RenderizadorMapa::dibujar_capa_decoracion(const std::vector<DecoracionVisual>& capa,
                                               const SDL2pp::Point& camara) {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const SDL2pp::Rect pantalla(0, 0, ventana.x, ventana.y);
    for (const DecoracionVisual& decoracion: capa) {
        const SDL2pp::Rect destino(decoracion.destino_en_mundo.x - camara.x,
                                   decoracion.destino_en_mundo.y - camara.y,
                                   decoracion.destino_en_mundo.w, decoracion.destino_en_mundo.h);
        if (destino.Intersects(pantalla)) {
            renderizador.Copy(textura_de(decoracion), SDL2pp::NullOpt, destino);
        }
    }
}

void RenderizadorMapa::dibujar_decoracion(const SDL2pp::Point& camara) {
    dibujar_capa_decoracion(decoraciones, camara);
}

void RenderizadorMapa::dibujar_techo(const SDL2pp::Point& camara) {
    dibujar_capa_decoracion(techos, camara);
}
