#ifndef PANEL_CHAT_H
#define PANEL_CHAT_H

#include <cstddef>
#include <deque>
#include <optional>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "common/common_mensajes.h"

#include "parser_chat.h"

// Muestra las ultimas lineas de chat y maneja la barra donde se escribe.
class PanelChat {
private:
    static constexpr int TAMANIO_FUENTE = 16;
    static constexpr int ALTO_LINEA = 18;
    static constexpr int MARGEN = 10;
    static constexpr int ANCHO_PANEL = 480;
    static constexpr int ALTURA_BASE = 80;  // distancia al borde de abajo, para no tapar el inventario
    static constexpr std::size_t MAX_LINEAS_VISIBLES = 8;
    static constexpr std::size_t MAX_LINEAS_GUARDADAS = 50;
    static constexpr std::size_t MAX_CARACTERES_LINEA = 60;
    static constexpr std::size_t MAX_CARACTERES_ENTRADA = 90;
    static constexpr float SEGUNDOS_VISIBLE = 10.0F;
    static constexpr unsigned char MASCARA_UTF8 = 0xC0;
    static constexpr unsigned char CONTINUACION_UTF8 = 0x80;

    struct LineaChat {
        SDL2pp::Texture textura;
        float segundos_restantes;
    };

    SDL2pp::Renderer& renderizador;
    SDL2pp::Font fuente;
    ParserChat parser;
    std::deque<LineaChat> lineas;
    bool escribiendo;
    std::string entrada;
    std::optional<SDL2pp::Texture> textura_entrada;
    std::string entrada_renderizada;

    SDL2pp::Color color_de(TipoChat tipo) const;
    std::string formatear(const MensajeChat& mensaje) const;
    std::vector<std::string> dividir_en_lineas(const std::string& texto) const;
    std::vector<std::string> cortar_renglon(const std::string& renglon) const;
    std::size_t cantidad_a_mostrar() const;

    void abrir();
    void cerrar();
    void agregar_texto(const std::string& texto);
    void borrar_ultimo_caracter();
    std::optional<AccionCliente> enviar_entrada();
    void actualizar_textura_entrada();
    void dibujar_fondo(int y, int alto);

public:
    explicit PanelChat(SDL2pp::Renderer& renderizador);
    PanelChat(const PanelChat&) = delete;
    PanelChat& operator=(const PanelChat&) = delete;

    bool esta_escribiendo() const;
    void agregar_mensaje(const MensajeChat& mensaje);

    std::optional<AccionCliente> procesar_evento(const SDL_Event& evento, bool puede_abrirse);
    
    void avanzar(float segundos);
    void dibujar();
};

#endif
