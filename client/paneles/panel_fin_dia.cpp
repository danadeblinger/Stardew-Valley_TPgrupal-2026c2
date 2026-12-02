#include "panel_fin_dia.h"

#include <algorithm>
#include <numeric>
#include <sstream>

#include "common/common_constantes.h"

PanelFinDia::PanelFinDia(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        fuente(RUTA_FUENTE, FIN_DIA_TAMANIO_FUENTE),
        texto_ok(crear_texto(FIN_DIA_TEXTO_OK)),
        texto_espera(crear_texto(FIN_DIA_TEXTO_ESPERA)),
        visible(false),
        confirmado(false) {}

// corta por palabras para que cada linea entre en FIN_DIA_ANCHO_MAXIMO_TEXTO pixeles
std::vector<std::string> PanelFinDia::cortar_en_lineas(const std::string& contenido) const {
    std::vector<std::string> lineas;
    std::istringstream palabras(contenido);
    std::string palabra;
    std::string actual;

    while (palabras >> palabra) {
        const std::string candidata = actual.empty() ? palabra : actual + " " + palabra;
        if (!actual.empty() && fuente.GetSizeUTF8(candidata).x > FIN_DIA_ANCHO_MAXIMO_TEXTO) {
            lineas.push_back(actual);
            actual = palabra;
        } else {
            actual = candidata;
        }
    }

    if (!actual.empty()) {
        lineas.push_back(actual);
    }
    return lineas;
}

// crea el lienzo con todas las lineas una abajo de otra
SDL2pp::Texture PanelFinDia::crear_texto(const std::string& contenido) {

    const SDL2pp::Color blanco(COLOR_BLANCO);
    const std::vector<std::string> lineas = cortar_en_lineas(contenido);
    const int alto_linea = fuente.GetLineSkip();

    const int ancho = std::accumulate(lineas.begin(), lineas.end(), 1,
                                      [this](int maximo, const std::string& linea) {
                                          return std::max(maximo, fuente.GetSizeUTF8(linea).x);
                                      });

    const int alto = std::max(1, static_cast<int>(lineas.size()) * alto_linea);

    SDL2pp::Texture resultado(renderizador, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
                              ancho, alto);

    resultado.SetBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetTarget(resultado);
    renderizador.SetDrawColor(0, 0, 0, 0);
    renderizador.Clear();

    for (std::size_t i = 0; i < lineas.size(); ++i) {
        SDL2pp::Texture linea(renderizador, fuente.RenderUTF8_Blended(lineas[i], blanco));
        const SDL2pp::Point tamanio = linea.GetSize();
        renderizador.Copy(linea, SDL2pp::NullOpt,
                          SDL2pp::Rect((ancho - tamanio.x) / 2, static_cast<int>(i) * alto_linea,
                                       tamanio.x, tamanio.y));
    }

    renderizador.SetTarget();
    return resultado;
}

void PanelFinDia::mostrar(const std::string& motivo) {
    visible = true;
    confirmado = false;
    texto_motivo.emplace(crear_texto(motivo.empty() ? FIN_DIA_TEXTO_POR_DEFECTO : motivo));
}

void PanelFinDia::ocultar() {
    visible = false;
    confirmado = false;
}

SDL2pp::Rect PanelFinDia::rect_boton() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    return SDL2pp::Rect(ventana.x / 2 - FIN_DIA_ANCHO_BOTON / 2,
                        ventana.y / 2 + FIN_DIA_DISTANCIA_AL_CENTRO - FIN_DIA_ALTO_BOTON / 2,
                        FIN_DIA_ANCHO_BOTON, FIN_DIA_ALTO_BOTON);
}

std::optional<AccionCliente> PanelFinDia::procesar_evento(const SDL_Event& evento) {
    if (!visible || confirmado) {
        return std::nullopt;
    }

    const bool apreto_enter = evento.type == SDL_KEYDOWN && !evento.key.repeat &&
                              evento.key.keysym.sym == SDLK_RETURN;

    const bool hizo_click = evento.type == SDL_MOUSEBUTTONDOWN &&
                            evento.button.button == SDL_BUTTON_LEFT &&
                            rect_boton().Contains(SDL2pp::Point(evento.button.x, evento.button.y));

    if (!apreto_enter && !hizo_click) {
        return std::nullopt;
    }

    confirmado = true;
    return AccionCliente{ConfirmarFinDiaMensaje{}};
}

void PanelFinDia::dibujar_centrado(SDL2pp::Texture& textura, int centro_x, int centro_y) {
    const SDL2pp::Point tamanio = textura.GetSize();
    renderizador.Copy(
            textura, SDL2pp::NullOpt,
            SDL2pp::Rect(centro_x - tamanio.x / 2, centro_y - tamanio.y / 2, tamanio.x, tamanio.y));
}

void PanelFinDia::dibujar() {
    if (!visible) {
        return;
    }

    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const int centro_x = ventana.x / 2;
    const int centro_y = ventana.y / 2;

    if (texto_motivo) {
        dibujar_centrado(*texto_motivo, centro_x,
                         centro_y - FIN_DIA_DISTANCIA_AL_CENTRO - texto_motivo->GetSize().y / 2);
    }

    if (confirmado) {
        dibujar_centrado(texto_espera, centro_x, centro_y + FIN_DIA_DISTANCIA_AL_CENTRO);
        return;
    }

    const SDL2pp::Rect boton = rect_boton();
    renderizador.SetDrawColor(COLOR_MADERA_OSCURA);
    renderizador.FillRect(boton);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(boton);
    dibujar_centrado(texto_ok, boton.x + boton.w / 2, boton.y + boton.h / 2);
}
