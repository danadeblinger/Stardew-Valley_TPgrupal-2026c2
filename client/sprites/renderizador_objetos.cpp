#include "renderizador_objetos.h"

#include <stdexcept>

RenderizadorObjetos::RenderizadorObjetos(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        cofre_cerrado(cargar_frames("chest/chest_")),
        cofre_abierto(cargar_frames("chest/chest_open_")),
        pinches(cargar_frames("peaks/peaks_")),
        lanzallamas(cargar_frames("flamethrower/flamethrower_1_")) {}

// Carga prefijo1.png ... prefijoN.png.
// Ej: "chest/chest_" -> chest_1.png ... chest_4.png
std::vector<SDL2pp::Texture> RenderizadorObjetos::cargar_frames(const std::string& prefijo) {
    std::vector<SDL2pp::Texture> frames;
    for (int i = 1; i <= FRAMES_POR_ANIMACION; ++i) {
        frames.emplace_back(renderizador,
                            std::string(RUTA_ITEMS) + prefijo + std::to_string(i) + ".png");
    }
    return frames;
}

bool RenderizadorObjetos::es_objeto_fijo(TipoObjeto tipo) const {
    return tipo == TipoObjeto::COFRE_MAZMORRA || tipo == TipoObjeto::TRAMPA_PINCHES ||
           tipo == TipoObjeto::TRAMPA_LANZALLAMAS;
}

void RenderizadorObjetos::agregar(const ObjetoAgregadoMensaje& mensaje) {
    if (es_objeto_fijo(mensaje.tipo_objeto)) {
        objetos.insert_or_assign(mensaje.id, ObjetoVisual{mensaje.tipo_objeto, mensaje.x, mensaje.y,
                                                          mensaje.estado});
    }
}

void RenderizadorObjetos::actualizar(const ObjetoActualizadoMensaje& mensaje) {
    const auto it = objetos.find(mensaje.id_objeto);
    if (it != objetos.end()) {
        it->second.estado = mensaje.estado;
    }
}

void RenderizadorObjetos::eliminar(std::uint32_t id) { objetos.erase(id); }

// ETAPA_0 = cofre cerrado / trampa inactiva
// ETAPA_1 = cofre abierto / trampa activa
// Se usa el primer frame de cada animacion para el estado de reposo y el ultimo para el
// estado activo. Si al probar quedan al reves, hay que cambiar front() por back().
SDL2pp::Texture& RenderizadorObjetos::elegir_textura(const ObjetoVisual& objeto) {
    const bool etapa_1 = (objeto.estado == EstadoObjeto::ETAPA_1);
    switch (objeto.tipo) {
        case TipoObjeto::COFRE_MAZMORRA:
            return etapa_1 ? cofre_abierto.back() : cofre_cerrado.front();
        case TipoObjeto::TRAMPA_PINCHES:
            return etapa_1 ? pinches.back() : pinches.front();
        case TipoObjeto::TRAMPA_LANZALLAMAS:
            return etapa_1 ? lanzallamas.back() : lanzallamas.front();
        default:
            throw std::invalid_argument("Objeto fijo sin sprites");
    }
}

void RenderizadorObjetos::dibujar(const SDL2pp::Point& camara) {
    for (const auto& [id, objeto]: objetos) {
        const SDL2pp::Rect destino(static_cast<int>(objeto.x * ESCALA_MUNDO) - camara.x,
                                   static_cast<int>(objeto.y * ESCALA_MUNDO) - camara.y, LADO_TILE,
                                   LADO_TILE);
        renderizador.Copy(elegir_textura(objeto), SDL2pp::NullOpt, destino);
    }
}
