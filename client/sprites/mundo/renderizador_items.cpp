#include "renderizador_items.h"

#include <string>

#include "common/common_constantes.h"

RenderizadorItems::RenderizadorItems(SDL2pp::Renderer& renderizador, HojaMinerales& minerales):
        renderizador(renderizador),
        minerales(minerales),
        huevo(renderizador, RUTA_HUEVOS),
        tiempo(0) {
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
        // agregamos o sobreescribimos el item
        items.insert_or_assign(mensaje.id, ItemVisual{mensaje.tipo_objeto, mensaje.x, mensaje.y});
    }
}

void RenderizadorItems::eliminar(std::uint32_t id) { items.erase(id); }

void RenderizadorItems::avanzar(float segundos) { tiempo += segundos; }

void RenderizadorItems::dibujar(const SDL2pp::Point& camara) {
    const int frame = static_cast<int>(tiempo / DURACION_FRAME_MONEDA) % FRAMES_MONEDA;
    const int margen_mineral = (LADO_ITEM_PANTALLA - LADO_MINERAL_SUELO_PANTALLA) / 2;
    for (const auto& [id, item]: items) {
        const int x = static_cast<int>(item.x * ESCALA_MUNDO) - camara.x;
        const int y = static_cast<int>(item.y * ESCALA_MUNDO) - camara.y;
        const SDL2pp::Rect destino(x, y, LADO_ITEM_PANTALLA, LADO_ITEM_PANTALLA);
        if (item.tipo == TipoObjeto::MONEDA_ORO) {
            renderizador.Copy(frames_moneda[frame], SDL2pp::NullOpt, destino);
        } else if (minerales.tiene_sprite(item.tipo)) {
            minerales.dibujar(item.tipo, SDL2pp::Rect(x + margen_mineral, y + margen_mineral,
                                                      LADO_MINERAL_SUELO_PANTALLA,
                                                      LADO_MINERAL_SUELO_PANTALLA));
        } else if (item.tipo == TipoObjeto::HUEVO) {
            renderizador.Copy(huevo, SDL2pp::NullOpt, destino);
        }
    }
}

void RenderizadorItems::limpiar() { items.clear(); }
