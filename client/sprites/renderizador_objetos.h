#ifndef RENDERIZADOR_OBJETOS_H
#define RENDERIZADOR_OBJETOS_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include <utility>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"
#include "common/common_mensajes.h"

// Dibuja los objetos fijos de la mazmorra (cofres con oro y trampas)
class RenderizadorObjetos {
private:
    static constexpr int LADO_TILE = TAMANIO_TILE * ESCALA_MUNDO;
    static constexpr int FRAMES_POR_ANIMACION = 4;
    static constexpr int ANCHO_SPRITE_NPC = 16;
    static constexpr int ALTO_SPRITE_NPC = 32;

    struct ObjetoVisual {
        TipoObjeto tipo;
        float x;
        float y;
        EstadoObjeto estado;
    };

    SDL2pp::Renderer& renderizador;
    std::vector<SDL2pp::Texture> cofre_cerrado;
    std::vector<SDL2pp::Texture> cofre_abierto;
    std::vector<SDL2pp::Texture> pinches;
    std::vector<SDL2pp::Texture> lanzallamas;
    std::map<std::uint32_t, ObjetoVisual> objetos;
    SDL2pp::Texture cultivos;
    std::map<TipoObjeto, SDL2pp::Texture> npcs;

    std::vector<SDL2pp::Texture> cargar_frames(const std::string& prefijo);
    
    bool es_objeto_fijo(TipoObjeto tipo) const;
    bool es_npc(TipoObjeto tipo) const;
    bool es_cultivo(TipoObjeto tipo) const;

    SDL2pp::Texture& elegir_textura(const ObjetoVisual& objeto);
    
    int obtener_fila_cultivo(TipoObjeto tipo) const;
    int obtener_cantidad_etapas(TipoObjeto tipo) const;
    
    void dibujar_cultivo(const ObjetoVisual& objeto, const SDL2pp::Point& camara);
    void dibujar_npc(const ObjetoVisual& objeto, const SDL2pp::Point& camara);

    void cargar_npcs();

public:
    explicit RenderizadorObjetos(SDL2pp::Renderer& renderizador);
    RenderizadorObjetos(const RenderizadorObjetos&) = delete;
    RenderizadorObjetos& operator=(const RenderizadorObjetos&) = delete;

    void agregar(const ObjetoAgregadoMensaje& mensaje);
    void actualizar(const ObjetoActualizadoMensaje& mensaje);
    void eliminar(std::uint32_t id);
    void dibujar(const SDL2pp::Point& camara);
    void limpiar();
};

#endif