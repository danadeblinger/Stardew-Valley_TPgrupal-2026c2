#include "camara.h"

#include <algorithm>

#include "common/common_constantes.h"

int Camara::calcular_eje(int centro_jugador, int tamanio_ventana, int tamanio_mundo) const {
    if (tamanio_mundo <= tamanio_ventana) {
        // devuelve un offset negativo que para renderizar se vuelve positivo y queda centrado
        return (tamanio_mundo - tamanio_ventana) / 2;
    }
    return std::clamp(centro_jugador - tamanio_ventana / 2, 0, tamanio_mundo - tamanio_ventana);
}

SDL2pp::Point Camara::calcular_offset(const SDL2pp::Point& tamanio_ventana,
                                      const SDL2pp::Point& tamanio_mundo,
                                      const std::vector<JugadorDTO>& jugadores,
                                      std::uint32_t id_jugador_local) const {

    SDL2pp::Point centro(tamanio_mundo.x / 2, tamanio_mundo.y / 2);

    const auto it = std::find_if(jugadores.begin(), jugadores.end(),
                                 [id_jugador_local](const JugadorDTO& jugador) {
                                     return jugador.id == id_jugador_local;
                                 });
    if (it != jugadores.end()) {
        centro.x = static_cast<int>((it->x + MITAD_ANCHO_HITBOX_JUGADOR) * ESCALA_MUNDO);
        centro.y = static_cast<int>((it->y + MITAD_ALTO_HITBOX_JUGADOR) * ESCALA_MUNDO);
    }

    return SDL2pp::Point(calcular_eje(centro.x, tamanio_ventana.x, tamanio_mundo.x),
                         calcular_eje(centro.y, tamanio_ventana.y, tamanio_mundo.y));
}
