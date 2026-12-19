#ifndef PANEL_CONFIGURACION_H
#define PANEL_CONFIGURACION_H

#include <cstdint>
#include <string>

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
    static constexpr int TAMANIO_FUENTE = 15;
    static constexpr std::uint8_t ALPHA_FONDO = 120;

    // Tamanios de los assets (escala 1)
    static constexpr int ANCHO_MENU = 260;
    static constexpr int ALTO_MENU = 300;
    static constexpr int ANCHO_DESLIZADOR = 18;

    // Distribucion dentro del menu (escala 1)
    static constexpr int MARGEN_X = 24;
    static constexpr int ANCHO_ELEMENTO = ANCHO_MENU - 2 * MARGEN_X;
    static constexpr int ALTO_PISTA = 34;
    static constexpr int Y_PISTA_SONIDO = 46;
    static constexpr int Y_PISTA_MUSICA = 114;
    static constexpr int ALTO_BOTON = 36;
    static constexpr int Y_BOTON_CODIGO = 158;
    static constexpr int Y_BOTON_VOLVER = 200;
    static constexpr int Y_BOTON_SALIR = 242;

    // El menu ocupa como mucho esta parte de la ventana
    static constexpr float PORCENTAJE_VENTANA = 0.9F;
    static constexpr float ESCALA_MAXIMA = 3.0F;

    // Icono que abre el menu (en pixeles de pantalla)
    static constexpr int LADO_ICONO = 48;
    static constexpr int MARGEN_ICONO = 8;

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
    SDL2pp::Texture texto_porcentaje_sonido;
    SDL2pp::Texture texto_porcentaje_musica;
    SDL2pp::Texture texto_codigo;
    SDL2pp::Texture texto_volver;
    SDL2pp::Texture texto_salir;
    int tamanio_fuente_actual;
    int porcentaje_sonido_mostrado;
    int porcentaje_musica_mostrado;
    bool visible;
    Deslizador arrastrando;
    int volumen_sonido;
    int volumen_musica;

    float escala() const;
    int px(int valor) const;
    SDL2pp::Texture crear_texto(const std::string& texto);
    void actualizar_textos();

    SDL2pp::Rect rect_menu() const;
    SDL2pp::Rect rect_icono() const;
    SDL2pp::Rect rect_relativo(int x, int y, int ancho, int alto) const;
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

    void dibujar_texto_en(SDL2pp::Texture& texto, int x, int y);
    void dibujar_texto_centrado(SDL2pp::Texture& texto, const SDL2pp::Rect& caja);
    void dibujar_deslizador(const SDL2pp::Rect& pista, int volumen, SDL2pp::Texture& titulo,
                            SDL2pp::Texture& porcentaje);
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
