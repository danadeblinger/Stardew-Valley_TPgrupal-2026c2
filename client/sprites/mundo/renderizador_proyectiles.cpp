#include "renderizador_proyectiles.h"

#include <stdexcept>
#include <string>

#include "common/common_constantes.h"

RenderizadorProyectiles::RenderizadorProyectiles(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        llama(renderizador, std::string(RUTA_ENEMIGOS) + ARCHIVO_LLAMA) {}

void RenderizadorProyectiles::aplicar_color(TipoLlama tipo) {
    switch (tipo) {
        case TipoLlama::AZUL:
            llama.SetColorMod(COLOR_BLANCO.r, COLOR_BLANCO.g, COLOR_BLANCO.b);
            break;
        case TipoLlama::VERDE:
            llama.SetColorMod(COLOR_LLAMA_VERDE.r, COLOR_LLAMA_VERDE.g, COLOR_LLAMA_VERDE.b);
            break;
        default:
            throw std::invalid_argument("Tipo de llama desconocido");
    }
}

void RenderizadorProyectiles::sincronizar(const std::vector<ProyectilDTO>& nuevos) {
    proyectiles = nuevos;
}

void RenderizadorProyectiles::limpiar() { proyectiles.clear(); }

void RenderizadorProyectiles::dibujar(const SDL2pp::Point& camara) {
    for (const ProyectilDTO& proyectil: proyectiles) {
        aplicar_color(proyectil.tipo);
        const SDL2pp::Rect destino(static_cast<int>(proyectil.x * ESCALA_MUNDO) - camara.x,
                                   static_cast<int>(proyectil.y * ESCALA_MUNDO) - camara.y,
                                   LADO_PROYECTIL_PANTALLA, LADO_PROYECTIL_PANTALLA);
        renderizador.Copy(llama, SDL2pp::NullOpt, destino);
    }
}
