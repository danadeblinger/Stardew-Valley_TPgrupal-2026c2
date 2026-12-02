#include "renderizador_sangre.h"

#include "common/common_constantes.h"

RenderizadorSangre::RenderizadorSangre(SDL2pp::Renderer& renderizador):
        renderizador(renderizador), mancha(crear_mancha()) {}

SDL2pp::Texture RenderizadorSangre::crear_mancha() {
    // elijo que sea transparente y que se pueda bibujar dentro de ella
    SDL2pp::Texture textura(renderizador, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
                            SANGRE_LADO, SANGRE_LADO);

    textura.SetBlendMode(SDL_BLENDMODE_BLEND);  // se funda suavemente con el suelo
    renderizador.SetTarget(textura);
    renderizador.SetDrawColor(0, 0, 0, 0);
    renderizador.Clear();

    const SDL2pp::Color oscura(COLOR_SANGRE_OSCURA.r, COLOR_SANGRE_OSCURA.g, COLOR_SANGRE_OSCURA.b,
                               ALPHA_SANGRE);
    const SDL2pp::Color clara(COLOR_SANGRE_CLARA.r, COLOR_SANGRE_CLARA.g, COLOR_SANGRE_CLARA.b,
                              ALPHA_SANGRE);

    for (const auto& forma: SANGRE_MANCHAS) {
        renderizador.SetDrawColor(forma[4] == 0 ? oscura : clara);
        renderizador.FillRect(SDL2pp::Rect(forma[0], forma[1], forma[2], forma[3]));
    }

    renderizador.SetTarget();
    return textura;  // se guarda en mancha
}

bool RenderizadorSangre::sangra(const JugadorDTO& jugador) const {
    return jugador.esta_inconsciente || jugador.esta_grave;
}

void RenderizadorSangre::dibujar(const std::vector<JugadorDTO>& jugadores,
                                 const SDL2pp::Point& camara) {
    const int lado = SANGRE_LADO * ESCALA_MUNDO;
    for (const JugadorDTO& jugador: jugadores) {
        if (!sangra(jugador)) {
            continue;
        }
        const int x = static_cast<int>((jugador.x + MITAD_ANCHO_HITBOX_JUGADOR) * ESCALA_MUNDO) -
                      camara.x - lado / 2;
        const int y =
                static_cast<int>((jugador.y + MITAD_ALTO_HITBOX_JUGADOR + SANGRE_DESPLAZAMIENTO_Y) *
                                 ESCALA_MUNDO) -
                camara.y - lado / 2;
        renderizador.Copy(mancha, SDL2pp::NullOpt, SDL2pp::Rect(x, y, lado, lado));
    }
}
