#ifndef PANTALLA_H
#define PANTALLA_H

#include <cstdint>
#include <vector>
#include <SDL2pp/SDL2pp.hh>
#include <SDL2/SDL.h>
#include <string>

#include "common/common_dtos.h"
#include "common/common_mensajes.h"


enum class TipoPantalla : std::uint8_t {
    NINGUNA = 0x00,
    TITULO = 0x01,
    JUEGO = 0x03,
};

class Pantalla {
protected:
    SDL2pp::Renderer& renderizador;

public:
    explicit Pantalla(SDL2pp::Renderer& renderizador);
    Pantalla(const Pantalla&) = delete;
    Pantalla& operator=(const Pantalla&) = delete;

    virtual TipoPantalla manejar_evento(const SDL_Event& evento) = 0;
    
    virtual void dibujar() = 0;

    virtual void actualizar();
    
    virtual void actualizar_jugadores(const std::vector<JugadorDTO>&, std::uint32_t);
    
    virtual void actualizar_enemigos(const std::vector<EnemigoDTO>&);
    
    virtual void actualizar_proyectiles(const std::vector<ProyectilDTO>&);
    
    virtual void actualizar_dia(std::uint32_t dia);
    
    virtual void agregar_objeto(const ObjetoAgregadoMensaje&);
    
    virtual void actualizar_objeto(const ObjetoActualizadoMensaje&);
    
    virtual void eliminar_objeto(std::uint32_t);
    
    virtual void registrar_accion(const AccionRealizadaMensaje&);
    
    virtual void actualizar_inventario(const InventarioDTO&);
    
    virtual void seleccionar_slot(int);
    
    virtual void establecer_mapa(const MapaDatosDTO&);
    
    virtual void mostrar_fin_de_dia(const std::string& motivo);
    
    virtual bool esta_en_fin_de_dia() const;
    
    virtual SDL2pp::Point get_camara() const;

    virtual ~Pantalla() = default;
};

#endif
