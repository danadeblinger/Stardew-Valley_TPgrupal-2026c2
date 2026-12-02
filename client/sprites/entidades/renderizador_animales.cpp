#include "renderizador_animales.h"

#include <utility>

#include <SDL2/SDL.h>

#include "common/common_constantes.h"

namespace {
constexpr float DURACION_FRAME = 0.15f;
constexpr int CUADROS_POR_FILA = 4;

int obtener_frame(float tiempo) {
    return static_cast<int>(tiempo / DURACION_FRAME) % CUADROS_POR_FILA;
}
}  // namespace

RenderizadorAnimales::RenderizadorAnimales(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        vaca(renderizador, "client/Assets/Farm/Animals/Female Cow Brown.png"),
        gallina(renderizador, "client/Assets/Farm/Animals/Chicken Blonde  Green.png") {}

void RenderizadorAnimales::sincronizar(const std::vector<AnimalDTO>& nuevos) {
    std::map<std::uint32_t, AnimalVisual> actualizados;

    for (const AnimalDTO& dto: nuevos) {
        auto it = animales.find(dto.id);

        float tiempo = 0;
        if (it != animales.end() && it->second.moviendose == dto.esta_moviendose) {
            tiempo = it->second.tiempo_animacion;
        }

        actualizados.emplace(
                dto.id, AnimalVisual{dto.tipo, dto.x, dto.y, dto.dir, dto.esta_moviendose, tiempo});
    }

    animales = std::move(actualizados);
}

void RenderizadorAnimales::avanzar(float segundos) {
    for (auto& [id, animal]: animales) {
        if (animal.moviendose) {
            animal.tiempo_animacion += segundos;
        } else {
            animal.tiempo_animacion = 0;
        }
    }
}

void RenderizadorAnimales::dibujar_vaca(const AnimalVisual& animal, int frame, int x, int y) {
    int fila = 0;
    bool espejar = false;

    switch (animal.direccion) {
        case Direccion::ARRIBA:
            fila = 2;
            break;

        case Direccion::ABAJO:
            fila = 1;
            break;

        case Direccion::IZQUIERDA:
            fila = 0;
            break;

        case Direccion::DERECHA:
            fila = 0;
            espejar = true;
            break;
    }

    const SDL2pp::Rect origen(frame * LADO_SPRITE_VACA, fila * LADO_SPRITE_VACA, LADO_SPRITE_VACA,
                              LADO_SPRITE_VACA);
    const SDL2pp::Rect destino(x - OFFSET_VISUAL_VACA_X * ESCALA_MUNDO,
                               y - OFFSET_VISUAL_VACA_Y * ESCALA_MUNDO,
                               LADO_SPRITE_VACA * ESCALA_MUNDO, LADO_SPRITE_VACA * ESCALA_MUNDO);

    renderizador.Copy(vaca, origen, destino, ANGULO_SIN_GIRO, SDL2pp::NullOpt,
                      espejar ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void RenderizadorAnimales::dibujar_gallina(const AnimalVisual& animal, int frame, int x, int y) {
    int fila = 0;
    bool espejar = false;

    switch (animal.direccion) {
        case Direccion::ARRIBA:
            fila = 1;
            break;

        case Direccion::ABAJO:
            fila = 1;
            break;

        case Direccion::IZQUIERDA:
            fila = 0;
            break;

        case Direccion::DERECHA:
            fila = 0;
            espejar = true;
            break;
    }

    const SDL2pp::Rect origen(frame * LADO_SPRITE_GALLINA, fila * LADO_SPRITE_GALLINA,
                              LADO_SPRITE_GALLINA, LADO_SPRITE_GALLINA);
    const SDL2pp::Rect destino(x, y, LADO_SPRITE_GALLINA * ESCALA_MUNDO,
                               LADO_SPRITE_GALLINA * ESCALA_MUNDO);


    renderizador.Copy(gallina, origen, destino, ANGULO_SIN_GIRO, SDL2pp::NullOpt,
                      espejar ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void RenderizadorAnimales::dibujar_uno(std::uint32_t id, const SDL2pp::Point& camara) {
    auto it = animales.find(id);
    if (it == animales.end()) {
        return;
    }
    const AnimalVisual& animal = it->second;
    const int x = static_cast<int>(animal.x * ESCALA_MUNDO) - camara.x;
    const int y = static_cast<int>(animal.y * ESCALA_MUNDO) - camara.y;
    int frame = 0;
    if (animal.moviendose) {
        frame = obtener_frame(animal.tiempo_animacion);
    }
    if (animal.tipo == TipoObjeto::VACA) {
        dibujar_vaca(animal, frame, x, y);
    } else if (animal.tipo == TipoObjeto::GALLINA) {
        dibujar_gallina(animal, frame, x, y);
    }
}

void RenderizadorAnimales::dibujar(const SDL2pp::Point& camara) {
    for (const auto& [id, animal]: animales) {
        dibujar_uno(id, camara);
    }
}
