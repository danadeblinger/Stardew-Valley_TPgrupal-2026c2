#ifndef PANTALLA_JUEGO_H
#define PANTALLA_JUEGO_H

#include <cstdint>
#include <string>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "client/entrada/teclas_movimiento.h"
#include "client/entrada/traductor_click.h"
#include "client/sprites/renderizador_enemigos.h"
#include "client/sprites/renderizador_items.h"
#include "client/sprites/renderizador_jugadores.h"
#include "client/sprites/renderizador_mapa.h"
#include "client/sprites/renderizador_objetos.h"
#include "common/common_constantes.h"
#include "common/common_dtos.h"

#include "hud_oro.h"
#include "pantalla.h"

class PantallaJuego: public Pantalla {
private:
    SDL2pp::Renderer& renderizador;

    SDL2pp::Texture textura_pico;
    SDL2pp::Texture textura_espada;
    SDL2pp::Texture textura_pala;
    SDL2pp::Texture textura_misc;
    SDL2pp::Texture textura_reloj_arena;
    SDL2pp::Texture textura_cultivos;

    RenderizadorEnemigos enemigos;
    RenderizadorMapa renderizador_mapa;
    RenderizadorJugadores jugadores_visuales;
    RenderizadorItems items;
    RenderizadorObjetos objetos;

    HudOro hud_oro;

    std::vector<JugadorDTO> jugadores;
    std::vector<ProyectilDTO> proyectiles;

    InventarioDTO inventario_local{};

    std::uint32_t id_jugador_local;
    int slot_seleccionado;
    bool fin_de_dia;
    std::uint32_t dia_actual;

    TeclasMovimiento teclas;
    TraductorClick traductor;
    std::vector<AccionCliente> acciones_pendientes;

    void dibujar_proyectiles(const SDL2pp::Point& camara);
    void dibujar_barras();
    void dibujar_inventario();
    void dibujar_objeto(TipoObjeto objeto, const SDL2pp::Rect& destino);
    void dibujar_fin_de_dia();

public:
    explicit PantallaJuego(SDL2pp::Renderer& renderizador);

    TipoPantalla actualizar() override;
    void dibujar() override;

    SDL2pp::Point get_camara() const override;

    void actualizar_jugadores(const std::vector<JugadorDTO>& jugadores,
                              std::uint32_t id_jugador_local) override;

    void actualizar_enemigos(const std::vector<EnemigoDTO>& nuevos) override;

    void actualizar_proyectiles(const std::vector<ProyectilDTO>& nuevos) override;

    void actualizar_objeto(const ObjetoActualizadoMensaje& mensaje) override;

    void establecer_mapa(const MapaDatosDTO& nuevo) override;

    void registrar_accion(const AccionRealizadaMensaje& accion) override;

    void actualizar_inventario(const InventarioDTO& inventario) override;

    void seleccionar_slot(int slot) override;

    void agregar_objeto(const ObjetoAgregadoMensaje& mensaje) override;

    void eliminar_objeto(std::uint32_t id) override;

    void mostrar_fin_de_dia(const std::string& motivo) override;

    bool esta_en_fin_de_dia() const override;

    void actualizar_dia(std::uint32_t dia) override;

    void procesar_evento(const SDL_Event& evento) override;

    std::vector<AccionCliente> tomar_acciones() override;
};

#endif
