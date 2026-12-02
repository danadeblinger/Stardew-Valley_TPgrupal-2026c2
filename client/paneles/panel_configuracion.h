#ifndef PANEL_CONFIGURACION_H
#define PANEL_CONFIGURACION_H

#include <cstdint>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "client/audio/gestor_audio.h"

enum class OrdenConfiguracion : std::uint8_t {
    NINGUNA,
    ABRIO_MENU,
    PEDIR_CODIGO,
    VOLVER_AL_TITULO,
    SALIR
};

enum class Deslizador : std::uint8_t { NINGUNO, SONIDO, MUSICA };

struct ResultadoConfiguracion {
    bool consumido = false;
    OrdenConfiguracion orden = OrdenConfiguracion::NINGUNA;
};

class PanelConfiguracion {
private:
    static constexpr int TAMANIO_FUENTE = 14;
    static constexpr std::uint8_t ALPHA_FONDO = 120;

    // Tamanios de los assets
    static constexpr int ANCHO_MENU = 260;
    static constexpr int ALTO_MENU = 300;
    static constexpr int ANCHO_CELDA = 126;
    static constexpr int ALTO_CELDA = 71;
    static constexpr int ANCHO_DESLIZADOR = 18;

    // Posiciones en el menu
    static constexpr int X_IZQUIERDA = 2;
    static constexpr int X_DERECHA = 132;
    static constexpr int X_CENTRO = (ANCHO_MENU - ANCHO_CELDA) / 2;
    static constexpr int Y_FILA_1 = 28;
    static constexpr int Y_FILA_2 = 114;
    static constexpr int Y_FILA_3 = 200;

    // Icono que abre el menu
    static constexpr int LADO_ICONO = 16;
    static constexpr int MARGEN_ICONO = 6;

    SDL2pp::Renderer& renderizador;
    GestorAudio& audio;
    SDL2pp::Font fuente;

    SDL2pp::Texture textura_icono;
    SDL2pp::Texture textura_menu;
    SDL2pp::Texture textura_boton;
    SDL2pp::Texture textura_pista;
    SDL2pp::Texture textura_perilla;

    SDL2pp::Texture texto_sonido;
    SDL2pp::Texture texto_musica;
    SDL2pp::Texture texto_codigo;
    SDL2pp::Texture texto_volver;
    SDL2pp::Texture texto_salir;

    bool visible;
    Deslizador arrastrando;
    int volumen_sonido;
    int volumen_musica;

    SDL2pp::Rect rect_menu() const;
    SDL2pp::Rect rect_icono() const;
    SDL2pp::Rect rect_celda(int x_relativo, int y_relativo) const;
    SDL2pp::Rect rect_sonido() const;
    SDL2pp::Rect rect_musica() const;
    SDL2pp::Rect rect_codigo() const;
    SDL2pp::Rect rect_volver() const;
    SDL2pp::Rect rect_salir() const;
    SDL2pp::Rect rect_perilla(const SDL2pp::Rect& pista, int volumen) const;

    int volumen_en(const SDL2pp::Rect& pista, int x) const;
    void mover_deslizador(int x);
    void soltar_deslizador();
    OrdenConfiguracion procesar_clic(const SDL2pp::Point& clic);

    void dibujar_texto(SDL2pp::Texture& texto, const SDL2pp::Rect& celda);
    void dibujar_deslizador(const SDL2pp::Rect& pista, int volumen, SDL2pp::Texture& texto);
    void dibujar_boton(const SDL2pp::Rect& boton, SDL2pp::Texture& texto);

public:
    PanelConfiguracion(SDL2pp::Renderer& renderizador, GestorAudio& audio);

    PanelConfiguracion(const PanelConfiguracion&) = delete;
    PanelConfiguracion& operator=(const PanelConfiguracion&) = delete;

    bool esta_visible() const;
    void mostrar();
    void ocultar();

    ResultadoConfiguracion procesar_evento(const SDL_Event& evento);

    // Dibuja siempre el icono, y el menu solo si esta abierto
    void dibujar();
};

#endif
