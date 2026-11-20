#include "renderizador_enemigos.h"

#include <iterator>

RenderizadorEnemigos::RenderizadorEnemigos(SDL2pp::Renderer& renderizador):
        catalogo(renderizador) {}

int RenderizadorEnemigos::frames_de(const EnemigoVisual& visual) {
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

void RenderizadorEnemigos::dibujar(const SDL2pp::Point& camara) {
    for (auto& [id, visual]: visuales) {
        HojaSprites& hoja = catalogo.get_hoja(visual.get_tipo(), visual.get_estado());
        const SDL2pp::Point centro = visual.get_centro_pantalla();
        hoja.dibujar(visual.frame(hoja.get_cantidad_frames()),
                     SDL2pp::Point(centro.x - camara.x, centro.y - camara.y), ESCALA_MUNDO,
                     visual.esta_mirando_izquierda());
    }
}

void RenderizadorEnemigos::limpiar() { visuales.clear(); }
