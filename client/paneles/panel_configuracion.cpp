#include "panel_configuracion.h"

#include <algorithm>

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
        texto_sonido(renderizador, fuente.RenderUTF8_Blended("Sonido", COLOR_BLANCO)),
        texto_musica(renderizador, fuente.RenderUTF8_Blended("Música", COLOR_BLANCO)),
        texto_codigo(renderizador, fuente.RenderUTF8_Blended("Código Multiplayer", COLOR_BLANCO)),
        texto_volver(renderizador, fuente.RenderUTF8_Blended("Volver al título", COLOR_BLANCO)),
        texto_salir(renderizador, fuente.RenderUTF8_Blended("Salir", COLOR_BLANCO)),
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

SDL2pp::Rect PanelConfiguracion::rect_menu() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    return SDL2pp::Rect((ventana.x - ANCHO_MENU) / 2, (ventana.y - ALTO_MENU) / 2, ANCHO_MENU,
                        ALTO_MENU);
}

SDL2pp::Rect PanelConfiguracion::rect_icono() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    return SDL2pp::Rect(ventana.x - LADO_ICONO - MARGEN_ICONO,
                        ventana.y - LADO_ICONO - MARGEN_ICONO, LADO_ICONO, LADO_ICONO);
}

SDL2pp::Rect PanelConfiguracion::rect_celda(int x_relativo, int y_relativo) const {
    const SDL2pp::Rect menu = rect_menu();
    return SDL2pp::Rect(menu.x + x_relativo, menu.y + y_relativo, ANCHO_CELDA, ALTO_CELDA);
}

SDL2pp::Rect PanelConfiguracion::rect_sonido() const { return rect_celda(X_IZQUIERDA, Y_FILA_1); }
SDL2pp::Rect PanelConfiguracion::rect_musica() const { return rect_celda(X_DERECHA, Y_FILA_1); }
SDL2pp::Rect PanelConfiguracion::rect_codigo() const { return rect_celda(X_IZQUIERDA, Y_FILA_2); }
SDL2pp::Rect PanelConfiguracion::rect_volver() const { return rect_celda(X_DERECHA, Y_FILA_2); }
SDL2pp::Rect PanelConfiguracion::rect_salir() const { return rect_celda(X_CENTRO, Y_FILA_3); }

SDL2pp::Rect PanelConfiguracion::rect_perilla(const SDL2pp::Rect& pista, int volumen) const {
    const int recorrido = pista.w - ANCHO_DESLIZADOR;
    return SDL2pp::Rect(pista.x + recorrido * volumen / VOLUMEN_MAXIMO_PORCENTAJE, pista.y,
                        ANCHO_DESLIZADOR, pista.h);
}

int PanelConfiguracion::volumen_en(const SDL2pp::Rect& pista, int x) const {
    const int recorrido = pista.w - ANCHO_DESLIZADOR;
    const int desde_inicio = (x - pista.x) - ANCHO_DESLIZADOR / 2;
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

    if (evento.type == SDL_KEYDOWN && !evento.key.repeat && evento.key.keysym.sym == SDLK_ESCAPE) {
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

void PanelConfiguracion::dibujar_texto(SDL2pp::Texture& texto, const SDL2pp::Rect& celda) {
    const SDL2pp::Point tamanio = texto.GetSize();
    const SDL2pp::Rect destino(celda.x + (celda.w - tamanio.x) / 2,
                               celda.y + (celda.h - tamanio.y) / 2, tamanio.x, tamanio.y);

    texto.SetColorMod(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b);
    renderizador.Copy(texto, SDL2pp::NullOpt,
                      SDL2pp::Rect(destino.x + 1, destino.y + 1, destino.w, destino.h));

    texto.SetColorMod(COLOR_BLANCO.r, COLOR_BLANCO.g, COLOR_BLANCO.b);
    renderizador.Copy(texto, SDL2pp::NullOpt, destino);
}

void PanelConfiguracion::dibujar_deslizador(const SDL2pp::Rect& pista, int volumen,
                                            SDL2pp::Texture& texto) {
    renderizador.Copy(textura_pista, SDL2pp::NullOpt, pista);
    renderizador.Copy(textura_perilla, SDL2pp::NullOpt, rect_perilla(pista, volumen));
    dibujar_texto(texto, pista);
}

void PanelConfiguracion::dibujar_boton(const SDL2pp::Rect& boton, SDL2pp::Texture& texto) {
    renderizador.Copy(textura_boton, SDL2pp::NullOpt, boton);
    dibujar_texto(texto, boton);
}

void PanelConfiguracion::dibujar() {
    renderizador.Copy(textura_icono, SDL2pp::NullOpt, rect_icono());

    if (!visible) {
        return;
    }

    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(
            SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b, ALPHA_FONDO));
    renderizador.FillRect(SDL2pp::Rect(0, 0, ventana.x, ventana.y));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);

    renderizador.Copy(textura_menu, SDL2pp::NullOpt, rect_menu());

    dibujar_deslizador(rect_sonido(), volumen_sonido, texto_sonido);
    dibujar_deslizador(rect_musica(), volumen_musica, texto_musica);
    dibujar_boton(rect_codigo(), texto_codigo);
    dibujar_boton(rect_volver(), texto_volver);
    dibujar_boton(rect_salir(), texto_salir);
}
