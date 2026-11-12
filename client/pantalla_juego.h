#ifndef PANTALLA_JUEGO_H
#define PANTALLA_JUEGO_H

#include "pantalla.h"
#include <vector>
#include "common/common_dtos.h"
#include "client/sprites/renderizador_enemigos.h"

class PantallaJuego : public Pantalla {
private:
    SDL2pp::Texture farmhouse;
    SDL2pp::Texture furniture;
    SDL2pp::Texture farmer;
    SDL2pp::Texture townInteriors;

    std::vector<JugadorDTO> jugadores;
    std::vector<ProyectilDTO> proyectiles;
    RenderizadorEnemigos enemigos;
    void dibujar_proyectiles();

    std::uint32_t id_jugador_local = 0;
    std::uint16_t ultima_vida = 100;
    
    MapaDatosDTO mapa;
    SDL2pp::Color color_de(TipoTerreno terreno) const;
    void dibujar_terreno();
    void dibujar_obstaculos();

public:
    explicit PantallaJuego(SDL2pp::Renderer& renderizador);

    TipoPantalla manejar_evento(const SDL_Event& evento) override;

    void dibujar() override;
    void actualizar() override;
    void actualizar_jugadores(const std::vector<JugadorDTO>& jugadores, std::uint32_t id_jugador_local) override;
    void actualizar_enemigos(const std::vector<EnemigoDTO>& nuevos) override;
    void actualizar_proyectiles(const std::vector<ProyectilDTO>& nuevos) override;
    void establecer_mapa(const MapaDatosDTO& nuevo) override;
    void registrar_accion(const AccionRealizadaMensaje& accion) override;
};

#endif
