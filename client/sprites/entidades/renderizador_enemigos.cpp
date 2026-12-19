#include "renderizador_enemigos.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>

#include <SDL2/SDL.h>

#include "common/common_constantes.h"

namespace {
constexpr float PI = 3.14159265F;
constexpr float ESCALA = static_cast<float>(ESCALA_MUNDO);
constexpr float DURACION_ATAQUE_CALAVERA = 0.4F;
constexpr float DURACION_PARTICULAS_MUERTE = 0.7F;
constexpr float DURACION_PARTICULAS_GOLPE = 0.25F;
constexpr int CANTIDAD_PARTICULAS_MUERTE = 12;
constexpr int CANTIDAD_PARTICULAS_GOLPE = 5;
constexpr int CANTIDAD_PARTICULAS_ATAQUE = 6;

constexpr SDL_Color COLOR_GOLPE{255, 240, 200, 255};
constexpr SDL_Color COLOR_FUEGO{255, 150, 40, 255};

// Color de las chispas que sueltan al morir
SDL_Color color_de_muerte(TipoEnemigo tipo) {
    switch (tipo) {
        case TipoEnemigo::ESQUELETO:
            return SDL_Color{235, 235, 215, 255};
        case TipoEnemigo::ORCO:
            return SDL_Color{120, 200, 90, 255};
        case TipoEnemigo::VAMPIRO:
            return SDL_Color{190, 50, 70, 255};
        case TipoEnemigo::CALAVERA:
            return COLOR_FUEGO;
        default:
            return COLOR_GOLPE; }}
} // namespace

RenderizadorEnemigos::RenderizadorEnemigos(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        catalogo(renderizador),
        frames_calavera(cargar_frames_calavera()) {}

std::vector<SDL2pp::Texture> RenderizadorEnemigos::cargar_frames_calavera() {
    std::vector<SDL2pp::Texture> frames;
    for (int i = 1; i <= FRAMES_CALAVERA; ++i) {
        frames.emplace_back(renderizador, std::string(RUTA_ENEMIGOS) + PREFIJO_FRAMES_CALAVERA +
                                                  std::to_string(i) + EXTENSION_PNG); }
    return frames; }

int RenderizadorEnemigos::frames_de(const EnemigoVisual& visual) {
    if (visual.get_tipo() == TipoEnemigo::CALAVERA) {
        return FRAMES_CALAVERA; }
    return catalogo.get_hoja(visual.get_tipo(), visual.get_estado()).get_cantidad_frames(); }

void RenderizadorEnemigos::sincronizar(const std::vector<EnemigoDTO>& enemigos) {
    for (auto& [id, visual]: visuales) {
        visual.marcar_ausente(); }
    for (const EnemigoDTO& dto: enemigos) {
        const auto it = visuales.find(dto.id);
        if (it == visuales.end()) {
            visuales.emplace(dto.id, EnemigoVisual(dto));
        } else {
            it->second.sincronizar(dto); }}}

void RenderizadorEnemigos::reaccionar(std::uint32_t id, AccionAnimada accion) {
    const auto it = visuales.find(id);
    if (it != visuales.end()) {
        it->second.reaccionar(accion); }}

void RenderizadorEnemigos::avanzar(float segundos) {
    for (auto it = visuales.begin(); it != visuales.end();) {
        EnemigoVisual& visual = it->second;
        visual.avanzar(segundos, frames_de(visual));
        // El enemigo sale del snapshot apenas muere y lo conservamos hasta que termine su
        // animacion de muerte y se desvanezca, y recien ahi se descarta
        const bool descartar =
                !visual.esta_en_servidor() && (visual.get_estado() != EstadoVisual::MURIENDO ||
                                               visual.termino_de_desvanecerse(frames_de(visual)));
        it = descartar ? visuales.erase(it) : std::next(it); }}

// Decide el tinte, la transparencia y el movimiento extra segun lo que le esta pasando
RenderizadorEnemigos::Efecto RenderizadorEnemigos::calcular_efecto(const EnemigoVisual& visual) {
    Efecto efecto;
    const EstadoVisual estado = visual.get_estado();
    const float t = visual.tiempo_estado();
    const bool es_calavera = visual.get_tipo() == TipoEnemigo::CALAVERA;
    const float direccion = visual.esta_mirando_izquierda() ? -1.0F : 1.0F;

    if (estado == EstadoVisual::HERIDO) {
        // se pone rojo mientras dura el golpe
        efecto.tinte = SDL_Color{255, 110, 110, 255};
    } else if (estado == EstadoVisual::ATACANDO && es_calavera) {
        // la calavera no tiene sprites de ataque: se lanza hacia adelante y se agranda
        const float pulso = std::sin(PI * std::min(1.0F, t / DURACION_ATAQUE_CALAVERA));
        efecto.desplazamiento_x = static_cast<int>(direccion * pulso * 10.0F * ESCALA);
        efecto.escala = 1.0F + 0.35F * pulso;
        efecto.tinte = SDL_Color{255, 170, 110, 255};
    } else if (estado == EstadoVisual::MURIENDO) {
        const float inicio_desvanecer =
                static_cast<float>(frames_de(visual)) * DURACION_FRAME_ANIMACION;
        if (es_calavera) {
            // gira, se achica y se apaga como una llama
            const float p = std::min(1.0F, t / (inicio_desvanecer + DURACION_DESVANECIDO_ENEMIGO));
            efecto.angulo = static_cast<double>(direccion * p * 720.0F);
            efecto.escala = 1.0F - 0.8F * p;
            efecto.tinte = SDL_Color{255, 150, 60, 255};
            efecto.alpha = static_cast<std::uint8_t>(255.0F * (1.0F - p * p));
        } else if (t > inicio_desvanecer) {
            const float p =
                    std::min(1.0F, (t - inicio_desvanecer) / DURACION_DESVANECIDO_ENEMIGO);
            efecto.alpha = static_cast<std::uint8_t>(255.0F * (1.0F - p)); }}
    return efecto; }

void RenderizadorEnemigos::chispa(int centro_x, int centro_y, int lado, const SDL_Color& color,
                                  std::uint8_t alpha) {
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(SDL2pp::Color(color.r, color.g, color.b, alpha));
    renderizador.FillRect(SDL2pp::Rect(centro_x - lado / 2, centro_y - lado / 2, lado, lado));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE); }

// Chispas que salen volando: al recibir un golpe, al morir y cuando la calavera ataca
void RenderizadorEnemigos::dibujar_particulas(const EnemigoVisual& visual,
                                              const SDL2pp::Point& en_pantalla) {
    const EstadoVisual estado = visual.get_estado();
    const float t = visual.tiempo_estado();
    const bool es_calavera = visual.get_tipo() == TipoEnemigo::CALAVERA;

    SDL_Color color = COLOR_GOLPE;
    float duracion = 0.0F;
    int cantidad = 0;
    float subida = 0.0F;
    if (estado == EstadoVisual::MURIENDO) {
        color = color_de_muerte(visual.get_tipo());
        duracion = DURACION_PARTICULAS_MUERTE;
        cantidad = CANTIDAD_PARTICULAS_MUERTE;
        subida = 12.0F;
    } else if (estado == EstadoVisual::HERIDO) {
        duracion = DURACION_PARTICULAS_GOLPE;
        cantidad = CANTIDAD_PARTICULAS_GOLPE;
    } else if (estado == EstadoVisual::ATACANDO && es_calavera) {
        color = COLOR_FUEGO;
        duracion = DURACION_ATAQUE_CALAVERA;
        cantidad = CANTIDAD_PARTICULAS_ATAQUE;
    }
    if (cantidad == 0 || t >= duracion) {
        return; }

    const float p = t / duracion;
    for (int i = 0; i < cantidad; ++i) {
        const float angulo = 2.0F * PI * static_cast<float>(i) / static_cast<float>(cantidad) +
                             0.5F * static_cast<float>(i % 3);
        const float velocidad = 14.0F + 9.0F * static_cast<float>(i % 4);
        const int dx = static_cast<int>(std::cos(angulo) * velocidad * t * ESCALA);
        const int dy = static_cast<int>((std::sin(angulo) * velocidad - subida) * t * ESCALA);
        const int lado = std::max(2, static_cast<int>((3.0F - 2.0F * p) * ESCALA));
        chispa(en_pantalla.x + dx, en_pantalla.y + dy, lado, color,
               static_cast<std::uint8_t>(255.0F * (1.0F - p))); }}

void RenderizadorEnemigos::dibujar_con_hoja(const EnemigoVisual& visual,
                                            const SDL2pp::Point& en_pantalla,
                                            const Efecto& efecto) {
    HojaSprites& hoja = catalogo.get_hoja(visual.get_tipo(), visual.get_estado());
    hoja.dibujar(visual.frame(hoja.get_cantidad_frames()),
                 SDL2pp::Point(en_pantalla.x + efecto.desplazamiento_x, en_pantalla.y),
                 ESCALA_MUNDO, visual.esta_mirando_izquierda(), efecto.tinte, efecto.alpha); }

void RenderizadorEnemigos::dibujar_calavera(const EnemigoVisual& visual,
                                            const SDL2pp::Point& en_pantalla,
                                            const Efecto& efecto) {
    SDL2pp::Texture& frame = frames_calavera.at(visual.frame(FRAMES_CALAVERA));
    const SDL2pp::Point tamanio = frame.GetSize();
    const int ancho = static_cast<int>(static_cast<float>(tamanio.x) * ESCALA * efecto.escala);
    const int alto = static_cast<int>(static_cast<float>(tamanio.y) * ESCALA * efecto.escala);
    const int centro_x = en_pantalla.x + efecto.desplazamiento_x;
    const SDL2pp::Rect destino(centro_x - ancho / 2, en_pantalla.y - alto / 2, ancho, alto);
    frame.SetColorMod(efecto.tinte.r, efecto.tinte.g, efecto.tinte.b);
    frame.SetAlphaMod(efecto.alpha);
    renderizador.Copy(frame, SDL2pp::NullOpt, destino, efecto.angulo, SDL2pp::NullOpt,
                      visual.esta_mirando_izquierda() ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
    frame.SetColorMod(255, 255, 255);
    frame.SetAlphaMod(255); }

void RenderizadorEnemigos::dibujar(const SDL2pp::Point& camara) {
    for (auto& [id, visual]: visuales) {
        const SDL2pp::Point centro = visual.get_centro_pantalla();
        const SDL2pp::Point en_pantalla(centro.x - camara.x, centro.y - camara.y);
        const Efecto efecto = calcular_efecto(visual);
        if (visual.get_tipo() == TipoEnemigo::CALAVERA) {
            dibujar_calavera(visual, en_pantalla, efecto);
        } else {
            dibujar_con_hoja(visual, en_pantalla, efecto); }
        dibujar_particulas(visual, en_pantalla); }}

void RenderizadorEnemigos::limpiar() { visuales.clear(); }
