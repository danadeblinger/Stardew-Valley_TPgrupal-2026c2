#include "renderizador_jugadores.h"

#include <iterator>

#include "common/common_constantes.h"

RenderizadorJugadores::RenderizadorJugadores(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        catalogo(renderizador),
        fuente(RUTA_FUENTE, NOMBRE_JUGADOR_TAMANIO_FUENTE) {}

int RenderizadorJugadores::frames_de(const JugadorVisual& visual) {
    return catalogo.get_cuerpo(visual.get_estado()).get_cantidad_frames();
}

void RenderizadorJugadores::registrar_nombre(std::uint32_t id, const std::string& nombre) {
    if (nombre.empty()) {
        return;
    }
    fuente.SetOutline(NOMBRE_JUGADOR_BORDE);
    SDL2pp::Surface superficie_borde = fuente.RenderUTF8_Blended(nombre, COLOR_NEGRO);

    fuente.SetOutline(0);
    SDL2pp::Surface superficie_texto = fuente.RenderUTF8_Blended(nombre, COLOR_BLANCO);

    SDL2pp::Rect destino_texto(NOMBRE_JUGADOR_BORDE, NOMBRE_JUGADOR_BORDE,
                               superficie_texto.GetWidth(), superficie_texto.GetHeight());
    superficie_texto.Blit(SDL2pp::NullOpt, superficie_borde, destino_texto);

    etiquetas_nombres.insert_or_assign(id, SDL2pp::Texture(renderizador, superficie_borde));
}

void RenderizadorJugadores::dibujar_nombre(std::uint32_t id, const SDL2pp::Point& en_pantalla) {
    const auto it = etiquetas_nombres.find(id);
    if (it == etiquetas_nombres.end()) {
        return;
    }
    SDL2pp::Texture& textura = it->second;
    const int ancho = textura.GetWidth();
    const int alto = textura.GetHeight();
    const SDL2pp::Rect destino(en_pantalla.x - ancho / 2, en_pantalla.y - NOMBRE_JUGADOR_OFFSET_Y,
                               ancho, alto);
    renderizador.Copy(textura, SDL2pp::NullOpt, destino);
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

void RenderizadorJugadores::dibujar_uno(std::uint32_t id, const SDL2pp::Point& camara) {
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

    catalogo.get_cuerpo(estado, visual.get_ropa())
            .dibujar(frame, en_pantalla, ESCALA_MUNDO, espejar);
    catalogo.get_pelo(estado, visual.get_estilo_pelo())
            .dibujar(frame, en_pantalla, ESCALA_MUNDO, espejar);
    catalogo.get_herramienta(estado).dibujar(frame, en_pantalla, ESCALA_MUNDO, espejar);
    dibujar_nombre(id, en_pantalla);
}

void RenderizadorJugadores::dibujar(const SDL2pp::Point& camara) {
    for (auto& [id, visual]: visuales) {
        dibujar_uno(id, camara);
    }
}
