#include "renderizador_jugadores.h"

#include <iterator>

RenderizadorJugadores::RenderizadorJugadores(SDL2pp::Renderer& renderizador):
        catalogo(renderizador) {}

int RenderizadorJugadores::frames_de(const JugadorVisual& visual) {
    return catalogo.get_cuerpo(visual.get_estado()).get_cantidad_frames();
}

void RenderizadorJugadores::sincronizar(const std::vector<JugadorDTO>& jugadores) {
    for (auto& [id, visual]: visuales) {
        visual.marcar_ausente();
    }
    for (const JugadorDTO& dto: jugadores) {
        const auto it = visuales.find(dto.id);
        if (it == visuales.end()) {
            visuales.emplace(dto.id, JugadorVisual(dto));
        } else {
            it->second.sincronizar(dto);
        }
    }
}

void RenderizadorJugadores::reaccionar(std::uint32_t id, AccionAnimada accion,
                                       Direccion direccion) {
    const auto it = visuales.find(id);
    if (it != visuales.end()) {
        it->second.reaccionar(accion, direccion);
    }
}

void RenderizadorJugadores::avanzar(float segundos) {
    for (auto it = visuales.begin(); it != visuales.end();) {
        JugadorVisual& visual = it->second;
        visual.avanzar(segundos, frames_de(visual));
        it = visual.esta_en_servidor() ? std::next(it) : visuales.erase(it);
    }
}

void RenderizadorJugadores::dibujar_uno(
    std::uint32_t id, const SDL2pp::Point& camara) {
    auto it = visuales.find(id);
    if (it == visuales.end()) {
        return;
    }
    JugadorVisual& visual = it->second;
    const EstadoJugador estado = visual.get_estado();
    const SDL2pp::Point centro = visual.get_centro_pantalla();
    const SDL2pp::Point en_pantalla(centro.x - camara.x, centro.y - camara.y);
    const bool espejar = visual.esta_mirando_izquierda();

    HojaSprites& cuerpo = catalogo.get_cuerpo(estado);
    const int frame = visual.frame(cuerpo.get_cantidad_frames());

    cuerpo.dibujar(frame, en_pantalla, ESCALA_MUNDO, espejar);
    catalogo.get_pelo(estado, visual.get_estilo_pelo()).dibujar(frame, en_pantalla, ESCALA_MUNDO, espejar);
    catalogo.get_herramienta(estado).dibujar(frame, en_pantalla, ESCALA_MUNDO, espejar);
}


void RenderizadorJugadores::dibujar(const SDL2pp::Point& camara) {
    for (auto& [id, visual]: visuales) {
       dibujar_uno(id, camara);
    }
}
