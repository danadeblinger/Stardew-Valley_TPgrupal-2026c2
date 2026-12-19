#ifndef RENDERIZADOR_ANIMALES_H
#define RENDERIZADOR_ANIMALES_H

#include <cstdint>
#include <map>
#include <optional>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

class RenderizadorAnimales {
private:
    struct AnimalVisual {
        TipoObjeto tipo;
        float x;
        float y;
        Direccion direccion;
        bool moviendose;
        float tiempo_animacion;
        // Animacion especial (ordeñe, puesta de huevo) y segundos desde que empezo
        std::optional<AccionAnimada> efecto;
        float tiempo_efecto;
    };

    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture vaca;
    SDL2pp::Texture gallina;
    SDL2pp::Texture leche;
    SDL2pp::Texture huevo;
    std::map<std::uint32_t, AnimalVisual> animales;

    void dibujar_vaca(const AnimalVisual& animal, int frame, int x, int y);
    void dibujar_gallina(const AnimalVisual& animal, int frame, int x, int y);

    int salto_en_pixeles(const AnimalVisual& animal) const;
    void dibujar_efecto(const AnimalVisual& animal, int x, int y);
    void dibujar_efecto_vaca(const AnimalVisual& animal, int x, int y);
    void dibujar_efecto_gallina(const AnimalVisual& animal, int x, int y);
    void dibujar_producto(SDL2pp::Texture& textura, int centro_x, int centro_y,
                          std::uint8_t alpha);
    void chispa(int centro_x, int centro_y, int lado, std::uint8_t alpha);

public:
    explicit RenderizadorAnimales(SDL2pp::Renderer& renderizador);

    void sincronizar(const std::vector<AnimalDTO>& nuevos);
    // Si el id es de un animal, empieza la animacion que corresponde a la accion
    void reaccionar(std::uint32_t id, AccionAnimada accion);
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
    void dibujar_uno(uint32_t id, const SDL2pp::Point& camara);
};

#endif
