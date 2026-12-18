#ifndef CATALOGO_SPRITES_JUGADOR_H
#define CATALOGO_SPRITES_JUGADOR_H

#include <cstdint>
#include <map>
#include <string>

#include <SDL2pp/SDL2pp.hh>

#include "client/sprites/base/hoja_sprites.h"
#include "common/common_constantes.h"

enum class EstadoJugador : std::uint8_t {
    QUIETO,
    CAMINANDO,
    ATACANDO,
    PICANDO,
    CAVANDO,
    REGANDO,
    MURIENDO
};

class CatalogoSpritesJugador {
private:
    struct DescriptorSprite {
        std::string carpeta;
        std::string animacion;
        int frames;
    };
    std::map<EstadoJugador, HojaSprites> cuerpos;
    std::map<EstiloPelo, std::map<EstadoJugador, HojaSprites>> pelos;
    std::map<EstadoJugador, HojaSprites> herramientas;
    SDL2pp::Renderer& renderer;
    std::map<int, HojaSprites> cuerpos_pintados;

    DescriptorSprite describir(EstadoJugador estado) const;
    std::string ruta_capa(const DescriptorSprite& descriptor, const std::string& capa) const;
    std::string nombre_pelo(EstiloPelo estilo) const;

public:
    explicit CatalogoSpritesJugador(SDL2pp::Renderer& renderizador);
    HojaSprites& get_cuerpo(EstadoJugador estado);
    HojaSprites& get_cuerpo(EstadoJugador estado, const ColorRopa& ropa);
    HojaSprites& get_pelo(EstadoJugador estado, EstiloPelo estilo);
    HojaSprites& get_herramienta(EstadoJugador estado);
};

#endif
