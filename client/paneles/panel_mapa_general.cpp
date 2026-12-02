#include "panel_mapa_general.h"

#include <algorithm>
#include <unordered_set>

#include "common/common_constantes.h"

PanelMapaGeneral::PanelMapaGeneral(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        img_granja(renderizador, RUTA_IMAGEN_GRANJA),
        img_pueblo(renderizador, RUTA_IMAGEN_PUEBLO),
        cuerpo_idle(renderizador,
                    std::string(RUTA_JUGADOR) + "IDLE/" + CAPA_CUERPO + "_idle_strip9.png"),
        pelo_idle(renderizador,
                  std::string(RUTA_JUGADOR) + "IDLE/" + ESTILO_PELO_JUGADOR + "_idle_strip9.png"),
        ancho_frame_jugador(0),
        alto_frame_jugador(0),
        fuente_titulo(RUTA_FUENTE, MAPA_GENERAL_FUENTE_TITULO),
        fuente_subtitulo(RUTA_FUENTE, MAPA_GENERAL_FUENTE_SUBTITULO),
        titulo_granja(renderizador, fuente_titulo.RenderUTF8_Blended(MAPA_GENERAL_TITULO_GRANJA,
                                                                     SDL2pp::Color(COLOR_DORADO))),
        titulo_pueblo(renderizador, fuente_titulo.RenderUTF8_Blended(MAPA_GENERAL_TITULO_PUEBLO,
                                                                     SDL2pp::Color(COLOR_DORADO))),
        texto_ayuda(renderizador, fuente_subtitulo.RenderUTF8_Blended(MAPA_GENERAL_SUBTITULO_AYUDA,
                                                                      SDL2pp::Color(COLOR_BLANCO))),
        texto_volver(renderizador, fuente_subtitulo.RenderUTF8_Blended(
                                           MAPA_GENERAL_TEXTO_VOLVER, SDL2pp::Color(COLOR_BLANCO))),
        texto_cerrar(renderizador, fuente_subtitulo.RenderUTF8_Blended(
                                           MAPA_GENERAL_TEXTO_CERRAR, SDL2pp::Color(COLOR_BLANCO))),
        visible(false) {
    const SDL2pp::Point tam = cuerpo_idle.GetSize();
    ancho_frame_jugador = tam.x / 9;
    alto_frame_jugador = tam.y;
}


bool PanelMapaGeneral::es_granja(const std::string& nombre_mapa) const {
    return nombre_mapa.find("granja") != std::string::npos;
}

bool PanelMapaGeneral::es_pueblo(const std::string& nombre_mapa) const {
    return nombre_mapa.find("pueblo") != std::string::npos;
}

bool PanelMapaGeneral::esta_visible() const { return visible; }

bool PanelMapaGeneral::procesar_evento(const SDL_Event& evento) {
    if (evento.type == SDL_KEYDOWN && !evento.key.repeat && evento.key.keysym.sym == SDLK_m) {
        visible = !visible;
        if (!visible) {
            zona_ampliada.reset();
        }
        return true;
    }

    if (visible && evento.type == SDL_MOUSEBUTTONDOWN && evento.button.button == SDL_BUTTON_LEFT) {
        const SDL2pp::Point click(evento.button.x, evento.button.y);
        const SDL2pp::Rect panel = rect_panel();

        if (rect_boton_cerrar(panel).Contains(click)) {
            visible = false;
            zona_ampliada.reset();
            return true;
        }


        // En vista ampliada solo se responde al boton volver
        if (zona_ampliada.has_value()) {
            if (rect_boton_volver(panel).Contains(click)) {
                zona_ampliada.reset();
            }
            return true;
        }
        // En vista doble se detecta el click sobre el granja o pueblo para ampliarlo
        if (rect_granja(panel).Contains(click)) {
            zona_ampliada = ZonaExterior::GRANJA;
            return true;
        }
        if (rect_pueblo(panel).Contains(click)) {
            zona_ampliada = ZonaExterior::PUEBLO;
            return true;
        }
    }

    return false;
}


// Actualiza la ultima posicion  de cada jugador conectado. Si entra a un interior, queda en la
// puerta (portal)
void PanelMapaGeneral::actualizar_ubicaciones(const std::vector<JugadorDTO>& jugadores) {
    std::unordered_set<std::uint32_t> activos;
    for (const JugadorDTO& jugador: jugadores) {
        activos.insert(jugador.id);

        if (es_granja(jugador.mapa)) {
            ultimas_posiciones[jugador.id] =
                    UltimaPosicionJugador{ZonaExterior::GRANJA, jugador.mapa, jugador.x, jugador.y};
        } else if (es_pueblo(jugador.mapa)) {
            ultimas_posiciones[jugador.id] =
                    UltimaPosicionJugador{ZonaExterior::PUEBLO, jugador.mapa, jugador.x, jugador.y};
        } else if (ultimas_posiciones.find(jugador.id) == ultimas_posiciones.end()) {
            const SDL2pp::Point tamanio_granja = img_granja.GetSize();
            ultimas_posiciones[jugador.id] =
                    UltimaPosicionJugador{ZonaExterior::GRANJA, NOMBRE_MAPA_INICIAL,
                                          (tamanio_granja.x * 0.5f) / ESCALA_MUNDO,
                                          (tamanio_granja.y * 0.35f) / ESCALA_MUNDO};
        }
    }

    // Elimina jugadores que se desconectaron de la partida
    for (auto it = ultimas_posiciones.begin(); it != ultimas_posiciones.end();) {
        if (activos.find(it->first) == activos.end()) {
            it = ultimas_posiciones.erase(it);
        } else {
            ++it;
        }
    }
}

// Calcula el panel principal: si hay zoom, ocupa toda la ventana. Caso contrario, se reduce en una
// vista doble
SDL2pp::Rect PanelMapaGeneral::rect_panel() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    if (zona_ampliada.has_value()) {
        const int margen = MAPA_GENERAL_MARGEN_INTERNO;
        return SDL2pp::Rect(margen, margen, ventana.x - 2 * margen, ventana.y - 2 * margen);
    }
    const int ancho = std::min(MAPA_GENERAL_ANCHO_MAX, ventana.x - MAPA_GENERAL_MARGEN_VENTANA);
    const int alto = std::min(MAPA_GENERAL_ALTO_MAX, ventana.y - MAPA_GENERAL_MARGEN_VENTANA);
    return SDL2pp::Rect((ventana.x - ancho) / 2, (ventana.y - alto) / 2, ancho, alto);
}

// Calcula el rectangulo de la granja en la columna izquierda
SDL2pp::Rect PanelMapaGeneral::rect_granja(const SDL2pp::Rect& panel) const {
    const SDL2pp::Point tamanio_granja = img_granja.GetSize();
    const float ratio_granja =
            static_cast<float>(tamanio_granja.x) / static_cast<float>(tamanio_granja.y);

    const int ancho_max = static_cast<int>((panel.w - 3 * MAPA_GENERAL_MARGEN_INTERNO) * 0.38f);
    const int alto_max = panel.h - MAPA_GENERAL_ALTO_CABECERA - MAPA_GENERAL_MARGEN_INTERNO;

    int ancho_granja = ancho_max;
    int alto_granja = static_cast<int>(ancho_granja / ratio_granja);
    if (alto_granja > alto_max) {
        alto_granja = alto_max;
        ancho_granja = static_cast<int>(alto_granja * ratio_granja);
    }

    const int y_centrado = panel.y + MAPA_GENERAL_ALTO_CABECERA + (alto_max - alto_granja) / 2;
    return SDL2pp::Rect(panel.x + MAPA_GENERAL_MARGEN_INTERNO, y_centrado, ancho_granja,
                        alto_granja);
}

SDL2pp::Rect PanelMapaGeneral::rect_pueblo(const SDL2pp::Rect& panel) const {
    const SDL2pp::Point tamanio_pueblo = img_pueblo.GetSize();
    const float ratio_pueblo =
            static_cast<float>(tamanio_pueblo.x) / static_cast<float>(tamanio_pueblo.y);

    const SDL2pp::Rect granja = rect_granja(panel);
    const int inicio_x = granja.x + granja.w + MAPA_GENERAL_MARGEN_INTERNO;
    const int ancho_max = (panel.x + panel.w - MAPA_GENERAL_MARGEN_INTERNO) - inicio_x;
    const int alto_max = panel.h - MAPA_GENERAL_ALTO_CABECERA - MAPA_GENERAL_MARGEN_INTERNO;

    int ancho_pueblo = ancho_max;
    int alto_pueblo = static_cast<int>(ancho_pueblo / ratio_pueblo);
    if (alto_pueblo > alto_max) {
        alto_pueblo = alto_max;
        ancho_pueblo = static_cast<int>(alto_pueblo * ratio_pueblo);
    }

    const int y_centrado = panel.y + MAPA_GENERAL_ALTO_CABECERA + (alto_max - alto_pueblo) / 2;
    return SDL2pp::Rect(inicio_x, y_centrado, ancho_pueblo, alto_pueblo);
}

// Centra el mapa ampliado ocupando el maximo espacio posible dentro del panel expandido
SDL2pp::Rect PanelMapaGeneral::rect_zona_ampliada(const SDL2pp::Rect& panel,
                                                  const SDL2pp::Point& tam_img) const {
    const float ratio = static_cast<float>(tam_img.x) / static_cast<float>(tam_img.y);
    const int alto_max = panel.h - MAPA_GENERAL_ALTO_CABECERA - MAPA_GENERAL_MARGEN_INTERNO;
    const int ancho_max = panel.w - 2 * MAPA_GENERAL_MARGEN_INTERNO;

    int ancho_dest = ancho_max;
    int alto_dest = static_cast<int>(ancho_dest / ratio);
    if (alto_dest > alto_max) {
        alto_dest = alto_max;
        ancho_dest = static_cast<int>(alto_dest * ratio);
    }

    return SDL2pp::Rect(panel.x + (panel.w - ancho_dest) / 2,
                        panel.y + MAPA_GENERAL_ALTO_CABECERA + (alto_max - alto_dest) / 2,
                        ancho_dest, alto_dest);
}

SDL2pp::Rect PanelMapaGeneral::rect_boton_volver(const SDL2pp::Rect& panel) const {
    return SDL2pp::Rect(panel.x + MAPA_GENERAL_MARGEN_INTERNO, panel.y + 8,
                        MAPA_GENERAL_ANCHO_BOTON, MAPA_GENERAL_ALTO_BOTON);
}

SDL2pp::Rect PanelMapaGeneral::rect_boton_cerrar(const SDL2pp::Rect& panel) const {
    return SDL2pp::Rect(panel.x + panel.w - MAPA_GENERAL_ANCHO_BOTON - MAPA_GENERAL_MARGEN_INTERNO,
                        panel.y + 8, MAPA_GENERAL_ANCHO_BOTON, MAPA_GENERAL_ALTO_BOTON);
}

void PanelMapaGeneral::dibujar_boton(const SDL2pp::Rect& rect, SDL2pp::Texture& texto,
                                     const SDL2pp::Color& color_fondo) {
    renderizador.SetDrawColor(color_fondo);
    renderizador.FillRect(rect);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(rect);

    const SDL2pp::Point tam = texto.GetSize();
    renderizador.Copy(texto, SDL2pp::NullOpt,
                      SDL2pp::Rect(rect.x + (rect.w - tam.x) / 2, rect.y + (rect.h - tam.y) / 2,
                                   tam.x, tam.y));
}

// Recorta la cabeza del jugador y se agrega un marco celeste al jugador local
void PanelMapaGeneral::dibujar_cabeza_jugador(const SDL2pp::Point& centro, bool es_local) {
    const int ancho_orig = MAPA_GENERAL_ANCHO_ORIGEN_CABEZA;
    const int alto_orig = MAPA_GENERAL_ALTO_ORIGEN_CABEZA;
    const SDL2pp::Rect origen(
            (ancho_frame_jugador - ancho_orig) / 2,
            (alto_frame_jugador - alto_orig) / 2 - MAPA_GENERAL_DESPLAZAMIENTO_Y_CABEZA, ancho_orig,
            alto_orig);

    // En vista ampliada se agranda la cabeza para mejor visibilidad
    const float escala = zona_ampliada.has_value() ? MAPA_GENERAL_ESCALA_CABEZA * 1.8 :
                                                     MAPA_GENERAL_ESCALA_CABEZA;
    const int ancho_dest = static_cast<int>(ancho_orig * escala);
    const int alto_dest = static_cast<int>(alto_orig * escala);
    const SDL2pp::Rect destino(centro.x - ancho_dest / 2, centro.y - alto_dest / 2, ancho_dest,
                               alto_dest);

    if (es_local) {
        const SDL2pp::Rect borde_ext(destino.x - 3, destino.y - 3, destino.w + 6, destino.h + 6);
        const SDL2pp::Rect borde_int(destino.x - 2, destino.y - 2, destino.w + 4, destino.h + 4);
        renderizador.SetDrawColor(COLOR_NEGRO);
        renderizador.DrawRect(borde_ext);
        renderizador.SetDrawColor(COLOR_CHAT_SISTEMA);
        renderizador.DrawRect(borde_int);
    }

    renderizador.Copy(cuerpo_idle, origen, destino);
    renderizador.Copy(pelo_idle, origen, destino);
}

// Convierte la posicion real de cada jugador en el mundo  a coordenadas dentro de la imagen del
// mapa dibujada en pantalla
void PanelMapaGeneral::dibujar_jugadores_en_zona(ZonaExterior zona,
                                                 const SDL2pp::Rect& rect_destino,
                                                 const SDL2pp::Point& tam_img,
                                                 std::uint32_t id_jugador_local) {
    for (const auto& [id, up]: ultimas_posiciones) {
        if (up.zona != zona) {
            continue;
        }
        // Se lleva el centro de la hitbox del jugador a la misma escala de pixeles que tiene la
        // imagen del mapa
        const float pos_x_img = (up.x + MITAD_ANCHO_HITBOX_JUGADOR) * ESCALA_MUNDO;
        const float pos_y_img = (up.y + MITAD_ALTO_HITBOX_JUGADOR) * ESCALA_MUNDO;

        // Se calcula  en que porcentaje del mapa esta el centro del jugador.
        // clamp acota para que la cabeza del jugador no se salga del limite del mapa
        const float rel_x = std::clamp(pos_x_img / tam_img.x, 0.03f, 0.97f);
        const float rel_y = std::clamp(pos_y_img / tam_img.y, 0.03f, 0.97f);

        const SDL2pp::Point centro(rect_destino.x + static_cast<int>(rel_x * rect_destino.w),
                                   rect_destino.y + static_cast<int>(rel_y * rect_destino.h));

        dibujar_cabeza_jugador(centro, id == id_jugador_local);
    }
}
void PanelMapaGeneral::dibujar(std::uint32_t id_jugador_local) {
    if (!visible) {
        return;
    }

    const SDL2pp::Point ventana = renderizador.GetOutputSize();

    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(
            SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b, ALPHA_FONDO_MAPA_GENERAL));
    renderizador.FillRect(SDL2pp::Rect(0, 0, ventana.x, ventana.y));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);

    const SDL2pp::Rect panel = rect_panel();
    dibujar_boton(rect_boton_cerrar(panel), texto_cerrar, SDL2pp::Color(COLOR_BARRA_VIDA));

    if (zona_ampliada.has_value()) {
        const bool zoom_es_granja = (*zona_ampliada == ZonaExterior::GRANJA);
        SDL2pp::Texture& img = zoom_es_granja ? img_granja : img_pueblo;
        SDL2pp::Texture& titulo = zoom_es_granja ? titulo_granja : titulo_pueblo;
        const SDL2pp::Rect rect_zoom = rect_zona_ampliada(panel, img.GetSize());

        const SDL2pp::Point tam_t = titulo.GetSize();
        renderizador.Copy(titulo, SDL2pp::NullOpt,
                          SDL2pp::Rect(rect_zoom.x + (rect_zoom.w - tam_t.x) / 2, panel.y + 6,
                                       tam_t.x, tam_t.y));
        renderizador.Copy(img, SDL2pp::NullOpt, rect_zoom);
        renderizador.SetDrawColor(COLOR_MADERA_CLARA);
        renderizador.DrawRect(rect_zoom);

        dibujar_jugadores_en_zona(*zona_ampliada, rect_zoom, img.GetSize(), id_jugador_local);
        dibujar_boton(rect_boton_volver(panel), texto_volver, SDL2pp::Color(COLOR_MADERA_OSCURA));
        return;
    }

    const SDL2pp::Rect r_granja = rect_granja(panel);
    const SDL2pp::Rect r_pueblo = rect_pueblo(panel);

    const SDL2pp::Point tam_tg = titulo_granja.GetSize();
    renderizador.Copy(titulo_granja, SDL2pp::NullOpt,
                      SDL2pp::Rect(r_granja.x + (r_granja.w - tam_tg.x) / 2, panel.y + 6, tam_tg.x,
                                   tam_tg.y));

    const SDL2pp::Point tam_tp = titulo_pueblo.GetSize();
    renderizador.Copy(titulo_pueblo, SDL2pp::NullOpt,
                      SDL2pp::Rect(r_pueblo.x + (r_pueblo.w - tam_tp.x) / 2, panel.y + 6, tam_tp.x,
                                   tam_tp.y));

    const int base_mapas_y = std::max(r_granja.y + r_granja.h, r_pueblo.y + r_pueblo.h);
    const SDL2pp::Point tam_ayuda = texto_ayuda.GetSize();
    renderizador.Copy(texto_ayuda, SDL2pp::NullOpt,
                      SDL2pp::Rect(panel.x + (panel.w - tam_ayuda.x) / 2, base_mapas_y + 10,
                                   tam_ayuda.x, tam_ayuda.y));

    renderizador.Copy(img_granja, SDL2pp::NullOpt, r_granja);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(r_granja);

    renderizador.Copy(img_pueblo, SDL2pp::NullOpt, r_pueblo);
    renderizador.DrawRect(r_pueblo);

    dibujar_jugadores_en_zona(ZonaExterior::GRANJA, r_granja, img_granja.GetSize(),
                              id_jugador_local);
    dibujar_jugadores_en_zona(ZonaExterior::PUEBLO, r_pueblo, img_pueblo.GetSize(),
                              id_jugador_local);
}
