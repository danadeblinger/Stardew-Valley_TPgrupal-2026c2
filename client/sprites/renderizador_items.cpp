#include "renderizador_items.h"

#include <string>

RenderizadorItems::RenderizadorItems(SDL2pp::Renderer& renderizador):
        renderizador(renderizador), minerales(renderizador, RUTA_MINERALES), tiempo(0) {
    for (int i = 1; i <= FRAMES_MONEDA; ++i) {
        frames_moneda.emplace_back(
                renderizador, std::string(RUTA_ITEMS) + "coin/coin_" + std::to_string(i) + ".png");
    }
}

bool RenderizadorItems::es_item_de_suelo(TipoObjeto tipo) const {
    return tipo == TipoObjeto::MONEDA_ORO || tipo == TipoObjeto::HUEVO ||
           (tipo >= TipoObjeto::CARBON && tipo <= TipoObjeto::ORO);
}

void RenderizadorItems::agregar(const ObjetoAgregadoMensaje& mensaje) {
    if (es_item_de_suelo(mensaje.tipo_objeto)) {
        items.insert_or_assign(mensaje.id, ItemVisual{mensaje.tipo_objeto, mensaje.x, mensaje.y});
    }
}

void RenderizadorItems::eliminar(std::uint32_t id) { items.erase(id); }

void RenderizadorItems::avanzar(float segundos) { tiempo += segundos; }

void RenderizadorItems::dibujar(const SDL2pp::Point& camara) {
    const int frame = static_cast<int>(tiempo / DURACION_FRAME_MONEDA) % FRAMES_MONEDA;
    for (const auto& [id, item]: items) {
        const SDL2pp::Rect destino(static_cast<int>(item.x * ESCALA_MUNDO) - camara.x,
                                   static_cast<int>(item.y * ESCALA_MUNDO) - camara.y,
                                   LADO_ITEM_PANTALLA, LADO_ITEM_PANTALLA);
        const std::optional<SDL2pp::Rect> recorte = recorte_mineral(item.tipo);
        if (item.tipo == TipoObjeto::MONEDA_ORO) {
            renderizador.Copy(frames_moneda[frame], SDL2pp::NullOpt, destino);
        } else if (recorte) {
            renderizador.Copy(minerales, *recorte, destino);
        } else {
            // todavia no hay sprite de huevos
            renderizador.SetDrawColor(SDL2pp::Color(COLOR_HUEVO, ALPHA_OPACO));
            renderizador.FillRect(destino);
        }
    }
}

std::optional<SDL2pp::Rect> RenderizadorItems::recorte_mineral(TipoObjeto tipo) const {
    switch (tipo) {
        case TipoObjeto::PLATA:
            return SDL2pp::Rect(GEMA_X, GEMA_Y_PLATA, GEMA_LADO, GEMA_LADO);
        case TipoObjeto::CARBON:
            return SDL2pp::Rect(GEMA_X, GEMA_Y_CARBON, GEMA_LADO, GEMA_LADO);
        case TipoObjeto::LAPISLAZULI:
            return SDL2pp::Rect(GEMA_X, GEMA_Y_LAPISLAZULI, GEMA_LADO, GEMA_LADO);
        case TipoObjeto::ORO:
            return SDL2pp::Rect(GEMA_X, GEMA_Y_ORO, GEMA_LADO, GEMA_LADO);
        default:
            return std::nullopt;
    }
}

void RenderizadorItems::limpiar() { items.clear(); }
