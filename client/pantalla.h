#ifndef PANTALLA_H
#define PANTALLA_H

#include <cstdint>
#include <string>
#include <vector>

#include <SDL2pp/SDL2pp.hh>
#include <SDL2/SDL.h>

#include "common/common_dtos.h"
#include "common/common_mensajes.h"

enum class TipoPantalla : std::uint8_t {
    NINGUNA = 0x00,
    SALIR = 0x01,
    TITULO = 0x02,
    JUEGO = 0x03,
    NUEVA_PARTIDA = 0x04,
    UNIRSE_PARTIDA = 0x05,
};

class Pantalla {
public:
    Pantalla();

    Pantalla(const Pantalla&) = delete;
    Pantalla& operator=(const Pantalla&) = delete;

    virtual TipoPantalla actualizar() = 0;
    virtual void dibujar() = 0;

    virtual void actualizar_jugadores(const std::vector<JugadorDTO>& jugadores,
                                      std::uint32_t id_jugador_local);

    virtual void actualizar_enemigos(const std::vector<EnemigoDTO>& enemigos);

    virtual void actualizar_proyectiles(const std::vector<ProyectilDTO>& proyectiles);

    virtual void actualizar_dia(std::uint32_t dia);

    virtual void agregar_objeto(const ObjetoAgregadoMensaje& mensaje);

    virtual void actualizar_objeto(const ObjetoActualizadoMensaje& mensaje);

    virtual void eliminar_objeto(std::uint32_t id);

    virtual void registrar_accion(const AccionRealizadaMensaje& accion);

    virtual void actualizar_inventario(const InventarioDTO& inventario);

    virtual void seleccionar_slot(int slot);

    virtual void establecer_mapa(const MapaDatosDTO& mapa);

    virtual void mostrar_fin_de_dia(const std::string& motivo);

    virtual void procesar_evento(const SDL_Event& evento);

    virtual bool esta_en_fin_de_dia() const;

    virtual SDL2pp::Point get_camara() const;

    virtual std::vector<AccionCliente> tomar_acciones();

    virtual ~Pantalla();
};

#endif
