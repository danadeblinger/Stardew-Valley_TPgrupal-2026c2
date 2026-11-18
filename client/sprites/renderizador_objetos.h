#ifndef RENDERIZADOR_OBJETOS_H
#define RENDERIZADOR_OBJETOS_H

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"
#include "common/common_mensajes.h"

#include "animacion.h"

// Dibuja los objetos fijos de la mazmorra (cofres con oro y trampas)
class RenderizadorObjetos {
private:
    static constexpr int LADO_TILE = TAMANIO_TILE * ESCALA_MUNDO;
    static constexpr int FRAMES_POR_ANIMACION = 4;
    static constexpr float DURACION_FRAME_OBJETO = 0.1F;
    static constexpr float SEGUNDOS_ANIMACION_TERMINADA = 1000.0F;
    static constexpr int ANCHO_SPRITE_NPC = 16; 
    static constexpr int ALTO_SPRITE_NPC = 32;
    // Orden en que se muestran los frames al activarse
    static constexpr std::array<int, FRAMES_POR_ANIMACION> ORDEN_COFRE{1, 0, 3, 2};
    static constexpr std::array<int, FRAMES_POR_ANIMACION> ORDEN_PINCHES{2, 3, 1, 0};
    static constexpr std::array<int, FRAMES_POR_ANIMACION> ORDEN_LANZALLAMAS{0, 1, 2, 3};

    struct ObjetoVisual {
        TipoObjeto tipo;
        float x;
        float y;
        EstadoObjeto estado;
        Animacion animacion;

        ObjetoVisual(TipoObjeto tipo, float x, float y, EstadoObjeto estado):
            tipo(tipo), x(x), y(y), estado(estado), animacion() {
            animacion.avanzar(SEGUNDOS_ANIMACION_TERMINADA);
        }
    };

    SDL2pp::Renderer& renderizador;
    std::vector<SDL2pp::Texture> cofre;
    std::vector<SDL2pp::Texture> pinches;
    std::vector<SDL2pp::Texture> lanzallamas;
    std::map<std::uint32_t, ObjetoVisual> objetos;
    SDL2pp::Texture cultivos;
    std::map<TipoObjeto, SDL2pp::Texture> npcs;

    std::vector<SDL2pp::Texture> cargar_frames(const std::string& prefijo);
    
    void cargar_npcs();
    bool es_objeto_fijo(TipoObjeto tipo) const;
    bool es_npc(TipoObjeto tipo) const;
    bool es_cultivo(TipoObjeto tipo) const;

    SDL2pp::Texture& elegir_textura(const ObjetoVisual& objeto);
    
    int obtener_fila_cultivo(TipoObjeto tipo) const;
    int obtener_cantidad_etapas(TipoObjeto tipo) const;
    
    void dibujar_cultivo(const ObjetoVisual& objeto, const SDL2pp::Point& camara);
    void dibujar_npc(const ObjetoVisual& objeto, const SDL2pp::Point& camara);

public:
    explicit RenderizadorObjetos(SDL2pp::Renderer& renderizador);
    RenderizadorObjetos(const RenderizadorObjetos&) = delete;
    RenderizadorObjetos& operator=(const RenderizadorObjetos&) = delete;

    void agregar(const ObjetoAgregadoMensaje& mensaje);
    void actualizar(const ObjetoActualizadoMensaje& mensaje);
    void eliminar(std::uint32_t id);
    void limpiar();
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
};

#endif