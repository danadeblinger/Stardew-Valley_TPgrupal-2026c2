#include "hud_reloj.h"

#include "common/common_constantes.h"

HudReloj::HudReloj(SDL2pp::Renderer& renderizador):
        renderizador(renderizador), fuente(RUTA_FUENTE, RELOJ_TAMANIO_FUENTE) {}

std::string HudReloj::formatear(std::uint32_t dia, std::uint8_t hora, std::uint8_t minuto) const {
    const int hora_del_dia = hora % HORAS_EN_UN_DIA;  // normalizo la hora en rg 0 a 23
    const bool es_pm = hora_del_dia >= HORAS_MEDIO_DIA;
    int hora_12 = hora_del_dia % HORAS_MEDIO_DIA;  // formateo a que se vea todo de 0 a 12

    if (hora_12 == 0) {
        hora_12 = HORAS_MEDIO_DIA;
    }

    // agrego un 0 ala izq si el min es menor a 10
    const std::string cero = (minuto < UMBRAL_DOS_DIGITOS) ? "0" : "";

    return "Día " + std::to_string(dia) + " - " + std::to_string(hora_12) + ":" + cero +
           std::to_string(static_cast<int>(minuto)) + (es_pm ? " pm" : " am");
}

void HudReloj::dibujar(std::uint32_t dia, std::uint8_t hora, std::uint8_t minuto) {
    const std::string texto = formatear(dia, hora, minuto);

    if (texto != texto_renderizado) {
        const SDL2pp::Color blanco = COLOR_BLANCO;
        textura.emplace(renderizador, fuente.RenderUTF8_Blended(texto, blanco));
        texto_renderizado = texto;
    }

    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const SDL2pp::Point tamanio = textura->GetSize();

    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(
            SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b, ALPHA_FONDO_RELOJ));
    renderizador.FillRect(SDL2pp::Rect(ventana.x - tamanio.x - RELOJ_MARGEN - RELOJ_RELLENO,
                                       RELOJ_MARGEN - RELOJ_RELLENO, tamanio.x + 2 * RELOJ_RELLENO,
                                       tamanio.y + 2 * RELOJ_RELLENO));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);

    renderizador.Copy(
            *textura, SDL2pp::NullOpt,
            SDL2pp::Rect(ventana.x - tamanio.x - RELOJ_MARGEN, RELOJ_MARGEN, tamanio.x, tamanio.y));
}
