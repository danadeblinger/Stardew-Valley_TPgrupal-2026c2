#ifndef PANTALLA_JUEGO_H
#define PANTALLA_JUEGO_H

#include <vector>

#include "client/sprites/renderizador_enemigos.h"
#include "client/sprites/renderizador_mapa.h"
#include "common/common_dtos.h"

#include "pantalla.h"

class PantallaJuego: public Pantalla {
private:
    SDL2pp::Texture farmer;
    SDL2pp::Texture textura_pico;
    SDL2pp::Texture textura_espada;
    SDL2pp::Texture textura_pala;
    SDL2pp::Texture textura_misc;
    RenderizadorEnemigos enemigos;
    RenderizadorMapa renderizador_mapa;

    std::vector<JugadorDTO> jugadores;
    std::vector<ProyectilDTO> proyectiles;
    InventarioDTO inventario_local{};
    std::uint32_t id_jugador_local = 0;
    int slot_seleccionado = CASILLERO_INICIAL_ESPADA;

    SDL2pp::Point calcular_camara() const;
    void dibujar_jugadores(const SDL2pp::Point& camara);
    void dibujar_jugador(const JugadorDTO& jugador, const SDL2pp::Point& camara);
    void dibujar_proyectiles(const SDL2pp::Point& camara);
    void dibujar_barras();
    void dibujar_inventario();
    void dibujar_objeto(TipoObjeto objeto, const SDL2pp::Rect& destino);

public:
    explicit PantallaJuego(SDL2pp::Renderer& renderizador);

    TipoPantalla manejar_evento(const SDL_Event& evento) override;
    void dibujar() override;
    void actualizar() override;
    void actualizar_jugadores(const std::vector<JugadorDTO>& jugadores,
        std::uint32_t id_jugador_local) override;
    void actualizar_enemigos(const std::vector<EnemigoDTO>& nuevos) override;
    void actualizar_proyectiles(const std::vector<ProyectilDTO>& nuevos) override;
    void establecer_mapa(const MapaDatosDTO& nuevo) override;
    void registrar_accion(const AccionRealizadaMensaje& accion) override;
    void actualizar_inventario(const InventarioDTO& inventario) override;
    void seleccionar_slot(int slot) override;
};

#endif
