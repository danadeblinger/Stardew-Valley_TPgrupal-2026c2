#include "catalogo_sprites_jugador.h"

#include <stdexcept>

CatalogoSpritesJugador::CatalogoSpritesJugador(SDL2pp::Renderer& renderizador):
        renderer(renderizador) {
    const EstadoJugador estados[] = {EstadoJugador::QUIETO,   EstadoJugador::CAMINANDO,
                                     EstadoJugador::ATACANDO, EstadoJugador::PICANDO,
                                     EstadoJugador::CAVANDO,  EstadoJugador::REGANDO,
                                     EstadoJugador::MURIENDO};
    const EstiloPelo estilos_pelo[] = {EstiloPelo::BOWL, EstiloPelo::CURLY, EstiloPelo::LONG,
                                       EstiloPelo::MOP,  EstiloPelo::SHORT, EstiloPelo::SPIKEY};
    for (const EstadoJugador estado: estados) {
        const DescriptorSprite d = describir(estado);
        cuerpos.try_emplace(estado, renderizador, ruta_capa(d, CAPA_CUERPO), d.frames);
        for (const EstiloPelo estilo: estilos_pelo) {
            pelos[estilo].try_emplace(estado, renderizador, ruta_capa(d, nombre_pelo(estilo)),
                                      d.frames);
        }
        herramientas.try_emplace(estado, renderizador, ruta_capa(d, CAPA_HERRAMIENTAS), d.frames);
    }
}

std::string CatalogoSpritesJugador::nombre_pelo(EstiloPelo estilo) const {
    switch (estilo) {
        case EstiloPelo::BOWL:
            return PELO_BOWLHAIR;
        case EstiloPelo::CURLY:
            return PELO_CURLYHAIR;
        case EstiloPelo::LONG:
            return PELO_LONGHAIR;
        case EstiloPelo::MOP:
            return PELO_MOPHAIR;
        case EstiloPelo::SHORT:
            return PELO_SHORTHAIR;
        case EstiloPelo::SPIKEY:
            return PELO_SPIKEYHAIR;
    }
    return PELO_LONGHAIR;
}

std::string CatalogoSpritesJugador::ruta_capa(const DescriptorSprite& d,
                                              const std::string& capa) const {
    return std::string(RUTA_JUGADOR) + d.carpeta + "/" + capa + "_" + d.animacion + "_strip" +
           std::to_string(d.frames) + ".png";
}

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
        case EstadoJugador::MURIENDO:
            return {"DEATH", "death", 13};
        default:
            throw std::invalid_argument("Estado de jugador sin sprites");
    }
}

HojaSprites& CatalogoSpritesJugador::get_pelo(EstadoJugador estado, EstiloPelo estilo) {
    return pelos.at(estilo).at(estado);
}

// Las hojas pintadas se crean la primera vez que se usan y quedan guardadas
HojaSprites& CatalogoSpritesJugador::get_cuerpo(EstadoJugador estado, const ColorRopa& ropa) {
    if (ropa.remera == 0 && ropa.pantalon == 0) {
        return get_cuerpo(estado);
    }
    const int clave = (static_cast<int>(estado) * CANTIDAD_COLORES_ROPA + ropa.remera) *
                              CANTIDAD_COLORES_ROPA +
                      ropa.pantalon;
    const auto it = cuerpos_pintados.find(clave);
    if (it != cuerpos_pintados.end()) {
        return it->second;
    }
    const DescriptorSprite d = describir(estado);
    SDL2pp::Surface original(ruta_capa(d, CAPA_CUERPO));
    SDL_Surface* convertida = SDL_ConvertSurfaceFormat(original.Get(), SDL_PIXELFORMAT_RGBA32, 0);
    if (convertida == nullptr) {
        throw std::runtime_error(SDL_GetError());
    }
    SDL2pp::Surface pintada(convertida);
    for (int y = 0; y < convertida->h; ++y) {
        Uint8* fila = static_cast<Uint8*>(convertida->pixels) + y * convertida->pitch;
        for (int x = 0; x < convertida->w; ++x) {
            Uint8* pixel = fila + x * 4;
            paleta_ropa::recolorear(pixel[0], pixel[1], pixel[2], ropa);
        }
    }
    return cuerpos_pintados
            .try_emplace(clave, renderer, SDL2pp::Texture(renderer, pintada), d.frames)
            .first->second;
}

HojaSprites& CatalogoSpritesJugador::get_herramienta(EstadoJugador estado) {
    return herramientas.at(estado);
}

HojaSprites& CatalogoSpritesJugador::get_cuerpo(EstadoJugador estado) { return cuerpos.at(estado); }
