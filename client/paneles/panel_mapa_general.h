#ifndef PANEL_MAPA_GENERAL_H
#define PANEL_MAPA_GENERAL_H

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

enum class ZonaExterior : std::uint8_t { GRANJA, PUEBLO };

struct UltimaPosicionJugador {
    ZonaExterior zona = ZonaExterior::GRANJA;
    std::string nombre_mapa;
    float x = 0;
    float y = 0;
};

class PanelMapaGeneral {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture img_granja;
    SDL2pp::Texture img_pueblo;
    SDL2pp::Texture cuerpo_idle;
    SDL2pp::Texture pelo_idle;
    int ancho_frame_jugador;
    int alto_frame_jugador;

    SDL2pp::Font fuente_titulo;
    SDL2pp::Font fuente_subtitulo;
    SDL2pp::Texture titulo_granja;
    SDL2pp::Texture titulo_pueblo;
    SDL2pp::Texture texto_ayuda;
    SDL2pp::Texture texto_volver;
    SDL2pp::Texture texto_cerrar;

    bool visible;
    std::optional<ZonaExterior> zona_ampliada;
    std::map<std::uint32_t, UltimaPosicionJugador> ultimas_posiciones;
    std::map<std::string, SDL2pp::Point> dimensiones_mapas_px;

    bool es_granja(const std::string& nombre_mapa) const;
    bool es_pueblo(const std::string& nombre_mapa) const;

    SDL2pp::Rect rect_panel() const;
    SDL2pp::Rect rect_granja(const SDL2pp::Rect& panel) const;
    SDL2pp::Rect rect_pueblo(const SDL2pp::Rect& panel) const;
    SDL2pp::Rect rect_zona_ampliada(const SDL2pp::Rect& panel, const SDL2pp::Point& tam_img) const;
    SDL2pp::Rect rect_boton_volver(const SDL2pp::Rect& panel) const;
    SDL2pp::Rect rect_boton_cerrar(const SDL2pp::Rect& panel) const;

    void dibujar_boton(const SDL2pp::Rect& rect, SDL2pp::Texture& texto, const SDL2pp::Color& color_fondo);
    void dibujar_cabeza_jugador(const SDL2pp::Point& centro, bool es_local);
    void dibujar_jugadores_en_zona(ZonaExterior zona, const SDL2pp::Rect& rect_destino, const SDL2pp::Point& tam_img_defecto, std::uint32_t id_jugador_local);


public:
    explicit PanelMapaGeneral(SDL2pp::Renderer& renderizador);

    bool esta_visible() const;
    bool procesar_evento(const SDL_Event& evento);
    void registrar_dimensiones_mapa(const MapaDatosDTO& mapa);
    void actualizar_ubicaciones(const std::vector<JugadorDTO>& jugadores);
    void dibujar(std::uint32_t id_jugador_local);

    PanelMapaGeneral(const PanelMapaGeneral&) = delete;
    PanelMapaGeneral& operator=(const PanelMapaGeneral&) = delete;
};

#endif