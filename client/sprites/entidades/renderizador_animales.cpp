#include "renderizador_animales.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <SDL2/SDL.h>

#include "common/common_constantes.h"

namespace {
constexpr float DURACION_FRAME = 0.15f;
constexpr int CUADROS_POR_FILA = 4;

constexpr float DURACION_ORDENIE = 1.4f;
constexpr float DURACION_PUESTA = 0.9f;
constexpr float PI = 3.14159265f;
constexpr float ESCALA = static_cast<float>(ESCALA_MUNDO);
constexpr int LADO_MAXIMO_PRODUCTO = 16;  // en pixeles del sprite, antes de escalar

int obtener_frame(float tiempo) {
    return static_cast<int>(tiempo / DURACION_FRAME) % CUADROS_POR_FILA; }

// Va de 0 a 1 mientras pasa el tiempo de la animacion
float progreso(float tiempo, float duracion) { return std::min(1.0f, tiempo / duracion); }

std::uint8_t a_alpha(float valor) {
    return static_cast<std::uint8_t>(std::clamp(valor, 0.0f, 255.0f)); }
} // namespace

RenderizadorAnimales::RenderizadorAnimales(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        vaca(renderizador, "client/Assets/Farm/Animals/Female Cow Brown.png"),
        gallina(renderizador, "client/Assets/Farm/Animals/Chicken Blonde  Green.png"),
        leche(renderizador, RUTA_LECHE),
        huevo(renderizador, RUTA_HUEVOS) {}

void RenderizadorAnimales::sincronizar(const std::vector<AnimalDTO>& nuevos) {
    std::map<std::uint32_t, AnimalVisual> actualizados;
    for (const AnimalDTO& dto: nuevos) {
        auto it = animales.find(dto.id);
        float tiempo = 0;
        std::optional<AccionAnimada> efecto;
        float tiempo_efecto = 0;
        if (it != animales.end()) {
            if (it->second.moviendose == dto.esta_moviendose) {
                tiempo = it->second.tiempo_animacion; }
            // la animacion especial sigue aunque llegue un snapshot nuevo
            efecto = it->second.efecto;
            tiempo_efecto = it->second.tiempo_efecto; }
        actualizados.emplace(dto.id, AnimalVisual{dto.tipo, dto.x, dto.y, dto.dir,
                                                  dto.esta_moviendose, tiempo, efecto,
                                                  tiempo_efecto}); }
    animales = std::move(actualizados); }

void RenderizadorAnimales::reaccionar(std::uint32_t id, AccionAnimada accion) {
    const auto it = animales.find(id);
    if (it == animales.end()) {
        return; }
    const bool vaca_ordeniada =
            accion == AccionAnimada::ORDENAR && it->second.tipo == TipoObjeto::VACA;
    const bool gallina_puso =
            accion == AccionAnimada::PONER_HUEVO && it->second.tipo == TipoObjeto::GALLINA;
    if (vaca_ordeniada || gallina_puso) {
        it->second.efecto = accion;
        it->second.tiempo_efecto = 0; }}

void RenderizadorAnimales::avanzar(float segundos) {
    for (auto& [id, animal]: animales) {
        if (animal.moviendose) {
            animal.tiempo_animacion += segundos;
        } else {
            animal.tiempo_animacion = 0; }
        if (animal.efecto) {
            animal.tiempo_efecto += segundos;
            const float duracion =
                    (*animal.efecto == AccionAnimada::ORDENAR) ? DURACION_ORDENIE : DURACION_PUESTA;
            if (animal.tiempo_efecto >= duracion) {
                animal.efecto.reset(); }}}}

void RenderizadorAnimales::dibujar_vaca(const AnimalVisual& animal, int frame, int x, int y) {
    int fila = 0;
    bool espejar = false;
    switch (animal.direccion) {
        case Direccion::ARRIBA:
            fila = 2;
            break;
        case Direccion::ABAJO:
            fila = 1;
            break;
        case Direccion::IZQUIERDA:
            fila = 0;
            break;
        case Direccion::DERECHA:
            fila = 0;
            espejar = true;
            break; }
    const SDL2pp::Rect origen(frame * LADO_SPRITE_VACA, fila * LADO_SPRITE_VACA, LADO_SPRITE_VACA,
                              LADO_SPRITE_VACA);
    const SDL2pp::Rect destino(x - OFFSET_VISUAL_VACA_X * ESCALA_MUNDO,
                               y - OFFSET_VISUAL_VACA_Y * ESCALA_MUNDO,
                               LADO_SPRITE_VACA * ESCALA_MUNDO, LADO_SPRITE_VACA * ESCALA_MUNDO);
    renderizador.Copy(vaca, origen, destino, ANGULO_SIN_GIRO, SDL2pp::NullOpt,
                      espejar ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE); }

void RenderizadorAnimales::dibujar_gallina(const AnimalVisual& animal, int frame, int x, int y) {
    int fila = 0;
    bool espejar = false;
    switch (animal.direccion) {
        case Direccion::ARRIBA:
            fila = 1;
            break;
        case Direccion::ABAJO:
            fila = 1;
            break;
        case Direccion::IZQUIERDA:
            fila = 0;
            break;
        case Direccion::DERECHA:
            fila = 0;
            espejar = true;
            break; }
    const SDL2pp::Rect origen(frame * LADO_SPRITE_GALLINA, fila * LADO_SPRITE_GALLINA,
                              LADO_SPRITE_GALLINA, LADO_SPRITE_GALLINA);
    const SDL2pp::Rect destino(x, y, LADO_SPRITE_GALLINA * ESCALA_MUNDO,
                               LADO_SPRITE_GALLINA * ESCALA_MUNDO);
    renderizador.Copy(gallina, origen, destino, ANGULO_SIN_GIRO, SDL2pp::NullOpt,
                      espejar ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE); }

// Cuanto se levanta el animal del suelo durante su animacion: la vaca da dos saltitos de
// contenta y la gallina se encoge y salta cuando pone el huevo
int RenderizadorAnimales::salto_en_pixeles(const AnimalVisual& animal) const {
    if (!animal.efecto) {
        return 0; }
    const float t = animal.tiempo_efecto;
    if (*animal.efecto == AccionAnimada::ORDENAR) {
        if (t > 0.8f) {
            return 0; }
        return static_cast<int>(std::fabs(std::sin(t * 2.0f * PI / 0.4f)) * 3.0f * ESCALA); }
    if (t > 0.3f) {
        return 0; }
    return static_cast<int>(std::sin(PI * t / 0.3f) * 5.0f * ESCALA); }

void RenderizadorAnimales::chispa(int centro_x, int centro_y, int lado, std::uint8_t alpha) {
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(SDL2pp::Color(255, 246, 170, alpha));
    renderizador.FillRect(SDL2pp::Rect(centro_x - lado / 2, centro_y - lado / 2, lado, lado));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE); }

// Dibuja la leche o el huevo (a escala del mundo y con transparencia)
void RenderizadorAnimales::dibujar_producto(SDL2pp::Texture& textura, int centro_x, int centro_y,
                                            std::uint8_t alpha) {
    const SDL2pp::Point tamanio = textura.GetSize();
    const float mayor = static_cast<float>(std::max(tamanio.x, tamanio.y));
    const float reduccion = std::min(1.0f, static_cast<float>(LADO_MAXIMO_PRODUCTO) / mayor);
    const int ancho = static_cast<int>(static_cast<float>(tamanio.x) * reduccion * ESCALA);
    const int alto = static_cast<int>(static_cast<float>(tamanio.y) * reduccion * ESCALA);
    textura.SetAlphaMod(alpha);
    renderizador.Copy(textura, SDL2pp::NullOpt,
                      SDL2pp::Rect(centro_x - ancho / 2, centro_y - alto / 2, ancho, alto));
    textura.SetAlphaMod(255); }

// La botella de leche sale del lomo de la vaca, sube y se desvanece, con unas chispas alrededor
void RenderizadorAnimales::dibujar_efecto_vaca(const AnimalVisual& animal, int x, int y) {
    const float t = animal.tiempo_efecto;
    const float p = progreso(t, DURACION_ORDENIE);
    const int centro_x = x + static_cast<int>(ANCHO_HITBOX_VACA * ESCALA / 2.0f);
    const int lomo_y = y - static_cast<int>(static_cast<float>(OFFSET_VISUAL_VACA_Y) * ESCALA) +
                       static_cast<int>(6.0f * ESCALA);
    const int botella_y = lomo_y - static_cast<int>(p * 24.0f * ESCALA);
    const float desvanecer = p < 0.7f ? 1.0f : 1.0f - (p - 0.7f) / 0.3f;
    dibujar_producto(leche, centro_x, botella_y, a_alpha(255.0f * desvanecer));

    for (int i = 0; i < 4; ++i) {
        const float angulo = PI / 2.0f * static_cast<float>(i) + PI / 4.0f + p * 1.5f;
        const float radio = (8.0f + 14.0f * p) * ESCALA;
        const int lado = std::max(2, static_cast<int>(2.0f * ESCALA * (1.0f - p * 0.5f)));
        chispa(centro_x + static_cast<int>(std::cos(angulo) * radio),
               botella_y + static_cast<int>(std::sin(angulo) * radio), lado,
               a_alpha(255.0f * (1.0f - p))); }}

// El huevo sale de la gallina, rebota hasta el piso y se desvanece (en ese momento aparece el
// huevo de verdad en el suelo)
void RenderizadorAnimales::dibujar_efecto_gallina(const AnimalVisual& animal, int x, int y) {
    const float t = animal.tiempo_efecto;
    if (t < 0.12f) {
        return; }
    const float u = std::min(1.0f, (t - 0.12f) / 0.5f);
    const float lado_salida = animal.direccion == Direccion::IZQUIERDA ? 1.0f : -1.0f;
    const float inicio_y = static_cast<float>(y) + 9.0f * ESCALA;
    const float piso_y = static_cast<float>(y) + 14.0f * ESCALA;
    const float huevo_x = static_cast<float>(x) + 8.0f * ESCALA + lado_salida * 9.0f * ESCALA * u;
    const float huevo_y = inicio_y + (piso_y - inicio_y) * u - std::sin(PI * u) * 8.0f * ESCALA;
    const float desvanecer = t < 0.65f ? 1.0f : 1.0f - (t - 0.65f) / (DURACION_PUESTA - 0.65f);
    dibujar_producto(huevo, static_cast<int>(huevo_x), static_cast<int>(huevo_y),
                     a_alpha(255.0f * desvanecer));

    if (u < 1.0f) {
        for (int i = 0; i < 3; ++i) {
            const float angulo = 2.1f * static_cast<float>(i) + t * 6.0f;
            const float radio = (4.0f + 8.0f * u) * ESCALA;
            chispa(static_cast<int>(huevo_x + std::cos(angulo) * radio),
                   static_cast<int>(huevo_y + std::sin(angulo) * radio), std::max(2, ESCALA_MUNDO),
                   a_alpha(255.0f * (1.0f - u))); }}}

void RenderizadorAnimales::dibujar_efecto(const AnimalVisual& animal, int x, int y) {
    if (!animal.efecto) {
        return; }
    if (animal.tipo == TipoObjeto::VACA) {
        dibujar_efecto_vaca(animal, x, y);
    } else if (animal.tipo == TipoObjeto::GALLINA) {
        dibujar_efecto_gallina(animal, x, y); }}

void RenderizadorAnimales::dibujar_uno(std::uint32_t id, const SDL2pp::Point& camara) {
    auto it = animales.find(id);
    if (it == animales.end()) {
        return; }
    const AnimalVisual& animal = it->second;
    const int x = static_cast<int>(animal.x * ESCALA_MUNDO) - camara.x;
    const int y = static_cast<int>(animal.y * ESCALA_MUNDO) - camara.y;
    int frame = 0;
    if (animal.moviendose) {
        frame = obtener_frame(animal.tiempo_animacion); }
    const int y_sprite = y - salto_en_pixeles(animal);
    if (animal.tipo == TipoObjeto::VACA) {
        dibujar_vaca(animal, frame, x, y_sprite);
    } else if (animal.tipo == TipoObjeto::GALLINA) {
        dibujar_gallina(animal, frame, x, y_sprite); }
    dibujar_efecto(animal, x, y); }

void RenderizadorAnimales::dibujar(const SDL2pp::Point& camara) {
    for (const auto& [id, animal]: animales) {
        dibujar_uno(id, camara); }}
