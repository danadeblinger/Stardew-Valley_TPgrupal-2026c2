#ifndef RENDERIZADOR_OBJETOS_H
#define RENDERIZADOR_OBJETOS_H

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"
#include "common/common_mensajes.h"
#include "client/sprites/base/animacion.h"
#include "client/sprites/base/hoja_minerales.h"
#include "client/sprites/base/iconos_objetos.h"

// Dibuja los objetos fijos de la mazmorra (cofres con oro y trampas)
class RenderizadorObjetos {
private:
    struct ObjetoVisual {
        TipoObjeto tipo;
        float x;
        float y;
        EstadoObjeto estado;
        Animacion animacion;
        Direccion orientacion;

        ObjetoVisual(TipoObjeto tipo, float x, float y, EstadoObjeto estado, Direccion orientacion):
            tipo(tipo), x(x), y(y), estado(estado), animacion(), orientacion(orientacion) {
            animacion.avanzar(SEGUNDOS_ANIMACION_TERMINADA);
        }
    };
    IconosObjetos& iconos;
    SDL2pp::Renderer& renderizador;
    HojaMinerales& minerales;
    std::vector<SDL2pp::Texture> cofre;
    std::vector<SDL2pp::Texture> pinches;
    std::vector<SDL2pp::Texture> lanzallamas;
    std::vector<SDL2pp::Texture> lanzallamas_horizontal;
    std::map<std::uint32_t, ObjetoVisual> objetos;
    SDL2pp::Texture cultivos;
    SDL2pp::Texture mueble_set;
    SDL2pp::Texture cofre_cerrado;
    SDL2pp::Texture cama;
    std::map<TipoObjeto, SDL2pp::Texture> npcs;

    std::vector<SDL2pp::Texture> cargar_frames(const std::string& prefijo);
    
    bool es_decoracion(TipoObjeto tipo) const;
    void cargar_npcs();
    bool es_objeto_fijo(TipoObjeto tipo) const;
    bool es_npc(TipoObjeto tipo) const;
    bool es_cultivo(TipoObjeto tipo) const;
    bool es_roca(TipoObjeto tipo) const;

    SDL2pp::Texture& elegir_textura(const ObjetoVisual& objeto);
    
    int obtener_fila_cultivo(TipoObjeto tipo) const;
    int obtener_cantidad_etapas(TipoObjeto tipo) const;
    
    void dibujar_cultivo(const ObjetoVisual& objeto, const SDL2pp::Point& camara);
    void dibujar_npc(const ObjetoVisual& objeto, const SDL2pp::Point& camara);
    void dibujar_roca(const ObjetoVisual& objeto, const SDL2pp::Point& camara);
    void dibujar_mueble_set(const ObjetoVisual& objeto, const SDL2pp::Point& camara);
    void dibujar_cama(const ObjetoVisual& objeto, const SDL2pp::Point& camara);

    bool esta_en_pantalla(const ObjetoVisual& objeto, const SDL2pp::Point& camara,
        const SDL2pp::Point& ventana) const;
    void dibujar_objeto(const ObjetoVisual& objeto, const SDL2pp::Point& camara);
    void dibujar_decoracion(const ObjetoVisual& objeto, const SDL2pp::Point& camara);
    void dibujar_objeto_animado(const ObjetoVisual& objeto, const SDL2pp::Point& camara);

    TipoObjeto mineral_de_roca(TipoObjeto roca) const;

    SDL_RendererFlip espejado_de(Direccion orientacion) const;

public:
    RenderizadorObjetos(SDL2pp::Renderer& renderizador, HojaMinerales& minerales, IconosObjetos& iconos);
 
    RenderizadorObjetos(const RenderizadorObjetos&) = delete;
    RenderizadorObjetos& operator=(const RenderizadorObjetos&) = delete;

    void agregar(const ObjetoAgregadoMensaje& mensaje);
    void actualizar(const ObjetoActualizadoMensaje& mensaje);
    void eliminar(std::uint32_t id);
    void limpiar();
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);

    bool abre_un_cofre(const ObjetoActualizadoMensaje& mensaje) const;
};

#endif