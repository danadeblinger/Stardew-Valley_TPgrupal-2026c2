#include "renderizador_enemigos.h"

#include <iterator>
#include <string>

#include <SDL2/SDL.h>

#include "common/common_constantes.h"

RenderizadorEnemigos::RenderizadorEnemigos(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        catalogo(renderizador),
        frames_calavera(cargar_frames_calavera()) {}

std::vector<SDL2pp::Texture> RenderizadorEnemigos::cargar_frames_calavera() {
    std::vector<SDL2pp::Texture> frames;
    for (int i = 1; i <= FRAMES_CALAVERA; ++i) {
        frames.emplace_back(renderizador, std::string(RUTA_ENEMIGOS) + PREFIJO_FRAMES_CALAVERA +
                                                  std::to_string(i) + EXTENSION_PNG);
    }
    return frames;
}

int RenderizadorEnemigos::frames_de(const EnemigoVisual& visual) {
    if (visual.get_tipo() == TipoEnemigo::CALAVERA) {
        return FRAMES_CALAVERA;
    }
    return catalogo.get_hoja(visual.get_tipo(), visual.get_estado()).get_cantidad_frames();
}

void RenderizadorEnemigos::sincronizar(const std::vector<EnemigoDTO>& enemigos) {
    for (auto& [id, visual]: visuales) {
        visual.marcar_ausente();
    }
    for (const EnemigoDTO& dto: enemigos) {
        const auto it = visuales.find(dto.id);
        if (it == visuales.end()) {
            visuales.emplace(dto.id, EnemigoVisual(dto));
        } else {
            it->second.sincronizar(dto);
        }
    }
}

void RenderizadorEnemigos::reaccionar(std::uint32_t id, AccionAnimada accion) {
    const auto it = visuales.find(id);
    if (it != visuales.end()) {
        it->second.reaccionar(accion);
    }
}

void RenderizadorEnemigos::avanzar(float segundos) {
    for (auto it = visuales.begin(); it != visuales.end();) {
        EnemigoVisual& visual = it->second;
        visual.avanzar(segundos, frames_de(visual));
        // El orco sale del snapshot apenas muere y lo conservamos hasta que
        // termine su animacion de muerte y recien ahi se descarta
        const bool descartar =
                !visual.esta_en_servidor() && (visual.get_estado() != EstadoVisual::MURIENDO ||
                                               visual.termino_de_morir(frames_de(visual)));
        it = descartar ? visuales.erase(it) : std::next(it);
    }
}

void RenderizadorEnemigos::dibujar_con_hoja(const EnemigoVisual& visual,
                                            const SDL2pp::Point& en_pantalla) {
    HojaSprites& hoja = catalogo.get_hoja(visual.get_tipo(), visual.get_estado());
    hoja.dibujar(visual.frame(hoja.get_cantidad_frames()), en_pantalla, ESCALA_MUNDO,
                 visual.esta_mirando_izquierda());
}

void RenderizadorEnemigos::dibujar_calavera(const EnemigoVisual& visual,
                                            const SDL2pp::Point& en_pantalla) {
    SDL2pp::Texture& frame = frames_calavera.at(visual.frame(FRAMES_CALAVERA));

    const SDL2pp::Point tamanio = frame.GetSize();
    const int ancho = tamanio.x * ESCALA_MUNDO;
    const int alto = tamanio.y * ESCALA_MUNDO;
    const SDL2pp::Rect destino(en_pantalla.x - ancho / 2, en_pantalla.y - alto / 2, ancho, alto);

    renderizador.Copy(frame, SDL2pp::NullOpt, destino, 0.0, SDL2pp::NullOpt,
                      visual.esta_mirando_izquierda() ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void RenderizadorEnemigos::dibujar(const SDL2pp::Point& camara) {
    for (auto& [id, visual]: visuales) {
        const SDL2pp::Point centro = visual.get_centro_pantalla();
        const SDL2pp::Point en_pantalla(centro.x - camara.x, centro.y - camara.y);
        if (visual.get_tipo() == TipoEnemigo::CALAVERA) {
            dibujar_calavera(visual, en_pantalla);
        } else {
            dibujar_con_hoja(visual, en_pantalla);
        }
    }
}

void RenderizadorEnemigos::limpiar() { visuales.clear(); }
