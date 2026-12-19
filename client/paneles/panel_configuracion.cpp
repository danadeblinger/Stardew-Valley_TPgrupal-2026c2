#include "panel_configuracion.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "common/common_constantes.h"

PanelConfiguracion::PanelConfiguracion(SDL2pp::Renderer& renderizador, GestorAudio& audio):
        renderizador(renderizador),
        audio(audio),
        fuente(RUTA_FUENTE, TAMANIO_FUENTE),
        textura_icono(renderizador, RUTA_ICONO),
        textura_menu(renderizador, RUTA_MENU),
        textura_boton(renderizador, RUTA_BOTON),
        textura_pista(renderizador, RUTA_PISTA),
        textura_perilla(renderizador, RUTA_PERILLA),
        texto_sonido(crear_texto("Sonido")),
        texto_musica(crear_texto("Música")),
        texto_porcentaje_sonido(crear_texto(std::to_string(audio.get_volumen_efectos()) + "%")),
        texto_porcentaje_musica(crear_texto(std::to_string(audio.get_volumen_musica()) + "%")),
        texto_codigo(crear_texto("Código Multiplayer")),
        texto_volver(crear_texto("Volver al título")),
        texto_salir(crear_texto("Salir")),
        tamanio_fuente_actual(TAMANIO_FUENTE),
        porcentaje_sonido_mostrado(audio.get_volumen_efectos()),
        porcentaje_musica_mostrado(audio.get_volumen_musica()),
        visible(false),
        arrastrando(Deslizador::NINGUNO),
        volumen_sonido(audio.get_volumen_efectos()),
        volumen_musica(audio.get_volumen_musica()) {}

bool PanelConfiguracion::esta_visible() const { return visible; }

void PanelConfiguracion::mostrar() {
    visible = true;
    arrastrando = Deslizador::NINGUNO;
    volumen_sonido = audio.get_volumen_efectos();
    volumen_musica = audio.get_volumen_musica();
}

void PanelConfiguracion::ocultar() {
    visible = false;
    arrastrando = Deslizador::NINGUNO;
}

// El menu se agranda con la ventana para que se vea bien con cualquier tamanio
float PanelConfiguracion::escala() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const float por_ancho = static_cast<float>(ventana.x) * PORCENTAJE_VENTANA / ANCHO_MENU;
    const float por_alto = static_cast<float>(ventana.y) * PORCENTAJE_VENTANA / ALTO_MENU;
    return std::clamp(std::min(por_ancho, por_alto), 1.0F, ESCALA_MAXIMA);
}

int PanelConfiguracion::px(int valor) const {
    return static_cast<int>(std::lround(static_cast<float>(valor) * escala()));
}

SDL2pp::Texture PanelConfiguracion::crear_texto(const std::string& texto) {
    return SDL2pp::Texture(renderizador, fuente.RenderUTF8_Blended(texto, COLOR_BLANCO));
}

// Los textos se vuelven a crear solo si cambio el tamanio o el valor
void PanelConfiguracion::actualizar_textos() {
    const int tamanio = std::max(
            TAMANIO_FUENTE, static_cast<int>(std::lround(TAMANIO_FUENTE * escala())));
    const bool cambio_fuente = (tamanio != tamanio_fuente_actual);
    if (cambio_fuente) {
        fuente = SDL2pp::Font(RUTA_FUENTE, tamanio);
        tamanio_fuente_actual = tamanio;
        texto_sonido = crear_texto("Sonido");
        texto_musica = crear_texto("Música");
        texto_codigo = crear_texto("Código Multiplayer");
        texto_volver = crear_texto("Volver al título");
        texto_salir = crear_texto("Salir");
    }
    if (cambio_fuente || volumen_sonido != porcentaje_sonido_mostrado) {
        texto_porcentaje_sonido = crear_texto(std::to_string(volumen_sonido) + "%");
        porcentaje_sonido_mostrado = volumen_sonido;
    }
    if (cambio_fuente || volumen_musica != porcentaje_musica_mostrado) {
        texto_porcentaje_musica = crear_texto(std::to_string(volumen_musica) + "%");
        porcentaje_musica_mostrado = volumen_musica;
    }
}

SDL2pp::Rect PanelConfiguracion::rect_menu() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const int ancho = px(ANCHO_MENU);
    const int alto = px(ALTO_MENU);
    return SDL2pp::Rect((ventana.x - ancho) / 2, (ventana.y - alto) / 2, ancho, alto);
}

SDL2pp::Rect PanelConfiguracion::rect_icono() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    return SDL2pp::Rect(ventana.x - LADO_ICONO - MARGEN_ICONO,
                        ventana.y - LADO_ICONO - MARGEN_ICONO, LADO_ICONO, LADO_ICONO);
}

SDL2pp::Rect PanelConfiguracion::rect_relativo(int x, int y, int ancho, int alto) const {
    const SDL2pp::Rect menu = rect_menu();
    return SDL2pp::Rect(menu.x + px(x), menu.y + px(y), px(ancho), px(alto));
}

SDL2pp::Rect PanelConfiguracion::rect_sonido() const {
    return rect_relativo(MARGEN_X, Y_PISTA_SONIDO, ANCHO_ELEMENTO, ALTO_PISTA);
}
SDL2pp::Rect PanelConfiguracion::rect_musica() const {
    return rect_relativo(MARGEN_X, Y_PISTA_MUSICA, ANCHO_ELEMENTO, ALTO_PISTA);
}
SDL2pp::Rect PanelConfiguracion::rect_codigo() const {
    return rect_relativo(MARGEN_X, Y_BOTON_CODIGO, ANCHO_ELEMENTO, ALTO_BOTON);
}
SDL2pp::Rect PanelConfiguracion::rect_volver() const {
    return rect_relativo(MARGEN_X, Y_BOTON_VOLVER, ANCHO_ELEMENTO, ALTO_BOTON);
}
SDL2pp::Rect PanelConfiguracion::rect_salir() const {
    return rect_relativo(MARGEN_X, Y_BOTON_SALIR, ANCHO_ELEMENTO, ALTO_BOTON);
}

SDL2pp::Rect PanelConfiguracion::rect_perilla(const SDL2pp::Rect& pista, int volumen) const {
    const int ancho_perilla = px(ANCHO_DESLIZADOR);
    const int recorrido = pista.w - ancho_perilla;
    return SDL2pp::Rect(pista.x + recorrido * volumen / VOLUMEN_MAXIMO_PORCENTAJE, pista.y,
                        ancho_perilla, pista.h);
}

int PanelConfiguracion::volumen_en(const SDL2pp::Rect& pista, int x) const {
    const int ancho_perilla = px(ANCHO_DESLIZADOR);
    const int recorrido = pista.w - ancho_perilla;
    const int desde_inicio = (x - pista.x) - ancho_perilla / 2;
    return std::clamp(desde_inicio * VOLUMEN_MAXIMO_PORCENTAJE / recorrido, 0,
                      VOLUMEN_MAXIMO_PORCENTAJE);
}

void PanelConfiguracion::mover_deslizador(int x) {
    if (arrastrando == Deslizador::SONIDO) {
        volumen_sonido = volumen_en(rect_sonido(), x);
        audio.set_volumen_efectos(volumen_sonido);
    } else if (arrastrando == Deslizador::MUSICA) {
        volumen_musica = volumen_en(rect_musica(), x);
        audio.set_volumen_musica(volumen_musica);
    }
}

void PanelConfiguracion::soltar_deslizador() {
    if (arrastrando == Deslizador::SONIDO) {
        // se emite un sonido para probar el volumen
        audio.reproducir(EfectoSonido::VENDER);
    }
    arrastrando = Deslizador::NINGUNO;
}

OrdenConfiguracion PanelConfiguracion::procesar_clic(const SDL2pp::Point& clic) {
    if (!rect_menu().Contains(clic)) {
        ocultar();
        return OrdenConfiguracion::NINGUNA;
    }
    if (rect_sonido().Contains(clic)) {
        arrastrando = Deslizador::SONIDO;
        mover_deslizador(clic.x);
        return OrdenConfiguracion::NINGUNA;
    }
    if (rect_musica().Contains(clic)) {
        arrastrando = Deslizador::MUSICA;
        mover_deslizador(clic.x);
        return OrdenConfiguracion::NINGUNA;
    }
    if (rect_codigo().Contains(clic)) {
        ocultar();
        return OrdenConfiguracion::PEDIR_CODIGO;
    }
    if (rect_volver().Contains(clic)) {
        ocultar();
        return OrdenConfiguracion::VOLVER_AL_TITULO;
    }
    if (rect_salir().Contains(clic)) {
        return OrdenConfiguracion::SALIR;
    }
    return OrdenConfiguracion::NINGUNA;
}

ResultadoConfiguracion PanelConfiguracion::procesar_evento(const SDL_Event& evento) {
    const bool clic_izquierdo =
            evento.type == SDL_MOUSEBUTTONDOWN && evento.button.button == SDL_BUTTON_LEFT;

    if (!visible) {
        if (clic_izquierdo &&
            rect_icono().Contains(SDL2pp::Point(evento.button.x, evento.button.y))) {
            mostrar();
            return ResultadoConfiguracion{true, OrdenConfiguracion::ABRIO_MENU};
        }
        return ResultadoConfiguracion{};
    }

    if (evento.type == SDL_KEYDOWN && !evento.key.repeat &&
        evento.key.keysym.sym == SDLK_ESCAPE) {
        ocultar();
    } else if (evento.type == SDL_MOUSEMOTION) {
        mover_deslizador(evento.motion.x);
    } else if (evento.type == SDL_MOUSEBUTTONUP && evento.button.button == SDL_BUTTON_LEFT) {
        soltar_deslizador();
    } else if (clic_izquierdo) {
        const OrdenConfiguracion orden =
                procesar_clic(SDL2pp::Point(evento.button.x, evento.button.y));
        return ResultadoConfiguracion{true, orden};
    }
    return ResultadoConfiguracion{true, OrdenConfiguracion::NINGUNA};
}

void PanelConfiguracion::dibujar_texto_en(SDL2pp::Texture& texto, int x, int y) {
    const SDL2pp::Point tamanio = texto.GetSize();
    const int sombra = std::max(1, static_cast<int>(std::lround(escala())));
    texto.SetColorMod(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b);
    renderizador.Copy(texto, SDL2pp::NullOpt,
                      SDL2pp::Rect(x + sombra, y + sombra, tamanio.x, tamanio.y));
    texto.SetColorMod(COLOR_BLANCO.r, COLOR_BLANCO.g, COLOR_BLANCO.b);
    renderizador.Copy(texto, SDL2pp::NullOpt, SDL2pp::Rect(x, y, tamanio.x, tamanio.y));
}

void PanelConfiguracion::dibujar_texto_centrado(SDL2pp::Texture& texto,
                                                const SDL2pp::Rect& caja) {
    const SDL2pp::Point tamanio = texto.GetSize();
    dibujar_texto_en(texto, caja.x + (caja.w - tamanio.x) / 2, caja.y + (caja.h - tamanio.y) / 2);
}

// El titulo y el porcentaje van arriba de la barra, no encima de ella
void PanelConfiguracion::dibujar_deslizador(const SDL2pp::Rect& pista, int volumen,
                                            SDL2pp::Texture& titulo,
                                            SDL2pp::Texture& porcentaje) {
    renderizador.Copy(textura_pista, SDL2pp::NullOpt, pista);
    renderizador.Copy(textura_perilla, SDL2pp::NullOpt, rect_perilla(pista, volumen));

    const int separacion = px(3);
    dibujar_texto_en(titulo, pista.x, pista.y - titulo.GetHeight() - separacion);
    dibujar_texto_en(porcentaje, pista.x + pista.w - porcentaje.GetWidth(),
                     pista.y - porcentaje.GetHeight() - separacion);
}

void PanelConfiguracion::dibujar_boton(const SDL2pp::Rect& boton, SDL2pp::Texture& texto) {
    renderizador.Copy(textura_boton, SDL2pp::NullOpt, boton);
    dibujar_texto_centrado(texto, boton);
}

void PanelConfiguracion::dibujar() {
    renderizador.Copy(textura_icono, SDL2pp::NullOpt, rect_icono());
    if (!visible) {
        return;
    }
    actualizar_textos();

    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(
            SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b, ALPHA_FONDO));
    renderizador.FillRect(SDL2pp::Rect(0, 0, ventana.x, ventana.y));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);

    renderizador.Copy(textura_menu, SDL2pp::NullOpt, rect_menu());
    dibujar_deslizador(rect_sonido(), volumen_sonido, texto_sonido, texto_porcentaje_sonido);
    dibujar_deslizador(rect_musica(), volumen_musica, texto_musica, texto_porcentaje_musica);
    dibujar_boton(rect_codigo(), texto_codigo);
    dibujar_boton(rect_volver(), texto_volver);
    dibujar_boton(rect_salir(), texto_salir);
}
