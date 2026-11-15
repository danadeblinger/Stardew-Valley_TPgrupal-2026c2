#include "catalogo_sprites_jugador.h"

#include <stdexcept>

CatalogoSpritesJugador::CatalogoSpritesJugador(SDL2pp::Renderer& renderizador) {
    const EstadoJugador estados[] = {EstadoJugador::QUIETO,   EstadoJugador::CAMINANDO,
                                     EstadoJugador::ATACANDO, EstadoJugador::PICANDO,
                                     EstadoJugador::CAVANDO,  EstadoJugador::REGANDO};
    for (const EstadoJugador estado: estados) {
        const DescriptorSprite d = describir(estado);
        cuerpos.try_emplace(estado, renderizador, ruta_capa(d, CAPA_CUERPO), d.frames);
        pelos.try_emplace(estado, renderizador, ruta_capa(d, ESTILO_PELO_JUGADOR), d.frames);
        herramientas.try_emplace(estado, renderizador, ruta_capa(d, CAPA_HERRAMIENTAS), d.frames);
    }
}

std::string CatalogoSpritesJugador::ruta_capa(const DescriptorSprite& d,
                                              const std::string& capa) const {
    return std::string(RUTA_JUGADOR) + d.carpeta + "/" + capa + "_" + d.animacion + "_strip" +
           std::to_string(d.frames) + ".png";
}

// La cant de frames sale del nombre de cada archivo
CatalogoSpritesJugador::DescriptorSprite CatalogoSpritesJugador::describir(
        EstadoJugador estado) const {
    switch (estado) {
        case EstadoJugador::QUIETO:
            return {"IDLE", "idle", 9};
        case EstadoJugador::CAMINANDO:
            return {"WALKING", "walk", 8};
        case EstadoJugador::ATACANDO:
            return {"ATTACK_WITH_SWORD", "attack", 10};
        case EstadoJugador::PICANDO:
            return {"MINING", "mining", 10};
        case EstadoJugador::CAVANDO:
            return {"DIG", "dig", 13};
        case EstadoJugador::REGANDO:
            return {"WATERING", "watering", 5};
        default:
            throw std::invalid_argument("Estado de jugador sin sprites");
    }
}

HojaSprites& CatalogoSpritesJugador::get_pelo(EstadoJugador estado) { return pelos.at(estado); }

HojaSprites& CatalogoSpritesJugador::get_herramienta(EstadoJugador estado) {
    return herramientas.at(estado);
}

HojaSprites& CatalogoSpritesJugador::get_cuerpo(EstadoJugador estado) { return cuerpos.at(estado); }
