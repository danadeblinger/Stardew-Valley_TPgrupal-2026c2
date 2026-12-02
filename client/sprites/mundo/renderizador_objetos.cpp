#include "renderizador_objetos.h"

#include <algorithm>
#include <cstdint>
#include <stdexcept>

RenderizadorObjetos::RenderizadorObjetos(SDL2pp::Renderer& renderizador, HojaMinerales& minerales,
                                         IconosObjetos& iconos):
        iconos(iconos),
        renderizador(renderizador),
        minerales(minerales),
        cofre(cargar_frames("chest/chest_open_")),
        pinches(cargar_frames("peaks/peaks_")),
        lanzallamas(cargar_frames("flamethrower/flamethrower_1_")),
        lanzallamas_horizontal(cargar_frames("flamethrower/flamethrower_2_")),
        cultivos(renderizador, RUTA_CULTIVOS),
        mueble_set(renderizador, RUTA_MUEBLE_SET),
        cofre_cerrado(renderizador, RUTA_COFRE_CERRADO),
        cama(renderizador, RUTA_CAMA) {
    cargar_npcs();
}

// Carga todos los frames
std::vector<SDL2pp::Texture> RenderizadorObjetos::cargar_frames(const std::string& prefijo) {
    std::vector<SDL2pp::Texture> frames;

    for (int i = 1; i <= FRAMES_POR_ANIMACION; ++i) {
        frames.emplace_back(renderizador,
                            std::string(RUTA_ITEMS) + prefijo + std::to_string(i) + ".png");
    }

    return frames;
}

bool RenderizadorObjetos::es_decoracion(TipoObjeto tipo) const {
    return tipo >= TipoObjeto::DECO_BARRIL_ARMAS && tipo <= TipoObjeto::DECO_ESTATUA;
}

bool RenderizadorObjetos::es_objeto_fijo(TipoObjeto tipo) const {
    return tipo == TipoObjeto::COFRE_MAZMORRA || tipo == TipoObjeto::COFRE ||
           tipo == TipoObjeto::TRAMPA_PINCHES || tipo == TipoObjeto::TRAMPA_LANZALLAMAS ||
           tipo == TipoObjeto::MUEBLE_SET || tipo == TipoObjeto::CAMA || es_npc(tipo) ||
           es_roca(tipo) || es_decoracion(tipo);
}


bool RenderizadorObjetos::es_cultivo(TipoObjeto tipo) const {
    return tipo == TipoObjeto::FRUTILLA || tipo == TipoObjeto::CEBOLLA_VERDEO ||
           tipo == TipoObjeto::PAPA || tipo == TipoObjeto::CALABAZA;
}

int RenderizadorObjetos::obtener_fila_cultivo(TipoObjeto tipo) const {
    switch (tipo) {
        case TipoObjeto::FRUTILLA:
            return 0;

        case TipoObjeto::CEBOLLA_VERDEO:
            return 1;

        case TipoObjeto::PAPA:
            return 2;

        case TipoObjeto::CALABAZA:
            return 3;

        default:
            return -1;
    }
}

int RenderizadorObjetos::obtener_cantidad_etapas(TipoObjeto tipo) const {
    switch (tipo) {
        case TipoObjeto::FRUTILLA:
        case TipoObjeto::CEBOLLA_VERDEO:
        case TipoObjeto::CALABAZA:
            return ETAPAS_CULTIVO_COMUN;

        case TipoObjeto::PAPA:
            return ETAPAS_PAPA;

        default:
            return 0;
    }
}

// registra un objeto interactivo
void RenderizadorObjetos::agregar(const ObjetoAgregadoMensaje& mensaje) {
    if (es_objeto_fijo(mensaje.tipo_objeto) || es_cultivo(mensaje.tipo_objeto)) {
        objetos.insert_or_assign(mensaje.id, ObjetoVisual{mensaje.tipo_objeto, mensaje.x, mensaje.y,
                                                          mensaje.estado, mensaje.orientacion});
    }
}

SDL_RendererFlip RenderizadorObjetos::espejado_de(Direccion orientacion) const {
    switch (orientacion) {
        case Direccion::ARRIBA:
            return SDL_FLIP_NONE;
        case Direccion::ABAJO:
            return SDL_FLIP_VERTICAL;
        case Direccion::DERECHA:
            return LANZALLAMAS_HORIZONTAL_MIRA_A_DERECHA ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;
        case Direccion::IZQUIERDA:
            return LANZALLAMAS_HORIZONTAL_MIRA_A_DERECHA ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
        default:
            throw std::invalid_argument("Orientacion desconocida");
    }
}

void RenderizadorObjetos::actualizar(const ObjetoActualizadoMensaje& mensaje) {
    const auto it = objetos.find(mensaje.id_objeto);

    if (it == objetos.end()) {
        return;
    }

    const bool cambio_estado = it->second.estado != mensaje.estado;

    if (cambio_estado || es_roca(it->second.tipo)) {
        it->second.estado = mensaje.estado;
        it->second.animacion.reiniciar();
    }
}

void RenderizadorObjetos::avanzar(float segundos) {
    for (auto& [id, objeto]: objetos) {
        objeto.animacion.avanzar(segundos);
    }
}

void RenderizadorObjetos::eliminar(std::uint32_t id) { objetos.erase(id); }
// Dibuja el cultivo usando la fila correspondiente y su etapa de crecimiento.
void RenderizadorObjetos::dibujar_cultivo(const ObjetoVisual& objeto, const SDL2pp::Point& camara) {

    const int fila = obtener_fila_cultivo(objeto.tipo);
    if (fila < 0) {
        return;
    }

    int etapa = static_cast<int>(objeto.estado);

    const int cantidad_etapas = obtener_cantidad_etapas(objeto.tipo);

    if (cantidad_etapas == 0) {
        return;
    }
    if (etapa >= cantidad_etapas) {
        etapa = cantidad_etapas - 1;
    }
    if (etapa < 0) {
        etapa = 0;
    }

    const SDL2pp::Rect origen(etapa * ANCHO_SPRITE_CULTIVO, fila * ALTO_SPRITE_CULTIVO,
                              ANCHO_SPRITE_CULTIVO, ALTO_SPRITE_CULTIVO);

    const int ancho_destino = ANCHO_SPRITE_CULTIVO * ESCALA_MUNDO;
    const int alto_destino = ALTO_SPRITE_CULTIVO * ESCALA_MUNDO;
    const SDL2pp::Rect destino(
            static_cast<int>(objeto.x * ESCALA_MUNDO) - camara.x,
            static_cast<int>(objeto.y * ESCALA_MUNDO) - camara.y - alto_destino / 2, ancho_destino,
            alto_destino);

    renderizador.Copy(cultivos, origen, destino);
}

// ETAPA_0 = cofre cerrado / trampa inactiva.
// ETAPA_1 = cofre abierto / trampa activa.
// selecciona el frame exacto que le corresponde mostrar
SDL2pp::Texture& RenderizadorObjetos::elegir_textura(const ObjetoVisual& objeto) {
    const int paso = objeto.animacion.frame(FRAMES_POR_ANIMACION, DURACION_FRAME_OBJETO, false);
    const bool activo = (objeto.estado == EstadoObjeto::ETAPA_1);
    const int posicion = activo ? paso : FRAMES_POR_ANIMACION - 1 - paso;

    switch (objeto.tipo) {
        case TipoObjeto::COFRE_MAZMORRA:
        case TipoObjeto::COFRE:
            return cofre[ORDEN_COFRE[posicion]];

        case TipoObjeto::TRAMPA_PINCHES:
            return pinches[ORDEN_PINCHES[posicion]];

        case TipoObjeto::TRAMPA_LANZALLAMAS: {
            const bool es_horizontal = objeto.orientacion == Direccion::IZQUIERDA ||
                                       objeto.orientacion == Direccion::DERECHA;
            std::vector<SDL2pp::Texture>& frames =
                    es_horizontal ? lanzallamas_horizontal : lanzallamas;
            return frames[ORDEN_LANZALLAMAS[posicion]];
        }

        default:
            throw std::invalid_argument("Objeto fijo sin sprites");
    }
}

bool RenderizadorObjetos::es_npc(TipoObjeto tipo) const {
    return tipo >= TipoObjeto::NPC_MARNIE && tipo <= TipoObjeto::NPC_ROBIN;
}

bool RenderizadorObjetos::es_roca(TipoObjeto tipo) const {
    return tipo >= TipoObjeto::ROCA_CARBON && tipo <= TipoObjeto::ROCA_ORO;
}

TipoObjeto RenderizadorObjetos::mineral_de_roca(TipoObjeto roca) const {
    switch (roca) {
        case TipoObjeto::ROCA_CARBON:
            return TipoObjeto::CARBON;
        case TipoObjeto::ROCA_LAPISLAZULI:
            return TipoObjeto::LAPISLAZULI;
        case TipoObjeto::ROCA_PLATA:
            return TipoObjeto::PLATA;
        case TipoObjeto::ROCA_ORO:
            return TipoObjeto::ORO;
        default:
            throw std::invalid_argument("Roca desconocida");
    }
}

// true si el mensaje es de un cofre de mazmorra que pasa de cerrado a abierto
bool RenderizadorObjetos::abre_un_cofre(const ObjetoActualizadoMensaje& mensaje) const {
    const auto it = objetos.find(mensaje.id_objeto);
    return it != objetos.end() && it->second.tipo == TipoObjeto::COFRE_MAZMORRA &&
           it->second.estado != mensaje.estado && mensaje.estado == EstadoObjeto::ETAPA_1;
}

void RenderizadorObjetos::cargar_npcs() {

    const std::pair<TipoObjeto, const char*> archivos[] = {
            {TipoObjeto::NPC_MARNIE, "NPC_Marnie.png"},
            {TipoObjeto::NPC_CLINT, "NPC_Clint.png"},
            {TipoObjeto::NPC_PIERRE, "NPC_Pierre.png"},
            {TipoObjeto::NPC_ROBIN, "NPC_Robin.png"},
    };

    for (const auto& [tipo, archivo]: archivos) {
        npcs.try_emplace(tipo, renderizador, std::string(RUTA_NPCS) + archivo);
    }
}

void RenderizadorObjetos::dibujar_npc(const ObjetoVisual& objeto, const SDL2pp::Point& camara) {
    const int ancho = ANCHO_SPRITE_NPC * ESCALA_MUNDO;
    const int alto = ALTO_SPRITE_NPC * ESCALA_MUNDO;
    const int centro_pies_x =
            static_cast<int>((objeto.x + NPC_ANCHO_HITBOX / 2) * ESCALA_MUNDO) - camara.x;
    const int suelo_y = static_cast<int>((objeto.y + NPC_ALTO_HITBOX) * ESCALA_MUNDO) - camara.y;

    // defino los rectangulos donde se pone el sprite
    const SDL2pp::Rect origen(0, 0, ANCHO_SPRITE_NPC, ALTO_SPRITE_NPC);
    const SDL2pp::Rect destino(centro_pies_x - ancho / 2, suelo_y - alto, ancho, alto);

    renderizador.Copy(npcs.at(objeto.tipo), origen, destino);
}

// La roca se va achicando con los golpes y tiembla horizontalmente en el golpe del pico
void RenderizadorObjetos::dibujar_roca(const ObjetoVisual& objeto, const SDL2pp::Point& camara) {
    const int etapa = std::min(static_cast<int>(objeto.estado), ETAPAS_MINERAL - 1);
    const int frame =
            objeto.animacion.frame(FRAMES_TEMBLOR_ROCA, DURACION_FRAME_TEMBLOR_ROCA, false);
    const int x = static_cast<int>(objeto.x * ESCALA_MUNDO) - camara.x +
                  DESPLAZAMIENTO_TEMBLOR_ROCA[frame];
    const int y = static_cast<int>(objeto.y * ESCALA_MUNDO) - camara.y;
    minerales.dibujar_roca(mineral_de_roca(objeto.tipo), etapa,
                           SDL2pp::Rect(x, y, LADO_TILE, LADO_TILE));
}

// El mueble va con el tamaño de su imagen, centrado en el tile
void RenderizadorObjetos::dibujar_mueble_set(const ObjetoVisual& objeto,
                                             const SDL2pp::Point& camara) {
    const int ancho = LADO_TILE;
    const int alto = LADO_TILE * mueble_set.GetHeight() / mueble_set.GetWidth();
    const int x = static_cast<int>(objeto.x * ESCALA_MUNDO) - camara.x + (LADO_TILE - ancho) / 2;
    const int y = static_cast<int>(objeto.y * ESCALA_MUNDO) - camara.y + LADO_TILE - alto;
    renderizador.Copy(mueble_set, SDL2pp::NullOpt, SDL2pp::Rect(x, y, ancho, alto));
}


void RenderizadorObjetos::dibujar_cama(const ObjetoVisual& objeto, const SDL2pp::Point& camara) {
    const int ancho = CAMA_ANCHO_EN_TILES * LADO_TILE;
    const int alto = ancho * cama.GetHeight() / cama.GetWidth();
    const int x = static_cast<int>(objeto.x * ESCALA_MUNDO) - camara.x;
    const int y = static_cast<int>(objeto.y * ESCALA_MUNDO) - camara.y +
                  (CAMA_ALTO_ZONA_EN_TILES * LADO_TILE) - alto;

    renderizador.Copy(cama, SDL2pp::NullOpt, SDL2pp::Rect(x, y, ancho, alto));
}

bool RenderizadorObjetos::esta_en_pantalla(const ObjetoVisual& objeto, const SDL2pp::Point& camara,
                                           const SDL2pp::Point& ventana) const {

    const int margen = MARGEN_CULLING_TILES * LADO_TILE;
    const int x = static_cast<int>(objeto.x * ESCALA_MUNDO) - camara.x;
    const int y = static_cast<int>(objeto.y * ESCALA_MUNDO) - camara.y;

    return x > -margen && x < ventana.x + margen && y > -margen && y < ventana.y + margen;
}

void RenderizadorObjetos::dibujar_decoracion(const ObjetoVisual& objeto,
                                             const SDL2pp::Point& camara) {

    const int posicion_x = static_cast<int>(objeto.x * ESCALA_MUNDO) - camara.x;
    const int posicion_y = static_cast<int>(objeto.y * ESCALA_MUNDO) - camara.y;

    iconos.dibujar_decoracion_en_mundo(objeto.tipo, posicion_x, posicion_y);
}

void RenderizadorObjetos::dibujar_objeto_animado(const ObjetoVisual& objeto,
                                                 const SDL2pp::Point& camara) {

    const SDL2pp::Rect destino(static_cast<int>(objeto.x * ESCALA_MUNDO) - camara.x,
                               static_cast<int>(objeto.y * ESCALA_MUNDO) - camara.y, LADO_TILE,
                               LADO_TILE);

    renderizador.Copy(elegir_textura(objeto), SDL2pp::NullOpt, destino, ANGULO_SIN_GIRO,
                      SDL2pp::NullOpt, espejado_de(objeto.orientacion));
}

void RenderizadorObjetos::dibujar_objeto(const ObjetoVisual& objeto, const SDL2pp::Point& camara) {
    if (es_cultivo(objeto.tipo)) {
        dibujar_cultivo(objeto, camara);

    } else if (es_npc(objeto.tipo)) {
        dibujar_npc(objeto, camara);

    } else if (es_roca(objeto.tipo)) {
        dibujar_roca(objeto, camara);

    } else if (objeto.tipo == TipoObjeto::MUEBLE_SET) {
        dibujar_mueble_set(objeto, camara);

    } else if (objeto.tipo == TipoObjeto::CAMA) {
        dibujar_cama(objeto, camara);

    } else if (es_decoracion(objeto.tipo)) {
        dibujar_decoracion(objeto, camara);

    } else {
        dibujar_objeto_animado(objeto, camara);
    }
}

void RenderizadorObjetos::dibujar(const SDL2pp::Point& camara) {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    for (const auto& [id, objeto]: objetos) {
        if (esta_en_pantalla(objeto, camara, ventana)) {
            dibujar_objeto(objeto, camara);
        }
    }
}

void RenderizadorObjetos::limpiar() { objetos.clear(); }
