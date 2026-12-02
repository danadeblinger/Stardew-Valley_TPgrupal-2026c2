#ifndef PANTALLA_JUEGO_H
#define PANTALLA_JUEGO_H

#include <cstdint>
#include <queue>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "client/audio/gestor_audio.h"
#include "client/chat/panel_chat.h"
#include "client/entrada/teclas_movimiento.h"
#include "client/entrada/traductor_click.h"
#include "client/hud/contador_cantidades.h"
#include "client/hud/hud_juego.h"
#include "client/juego/escena_mundo.h"
#include "client/paneles/gestor_paneles.h"
#include "client/pantalla.h"
#include "client/sprites/base/hoja_minerales.h"
#include "client/sprites/base/iconos_objetos.h"
#include "common/common_constantes.h"
#include "common/common_dtos.h"

class PantallaJuego: public Pantalla {
private:
    SDL2pp::Window ventana;
    SDL2pp::Renderer renderizador;

    HojaMinerales hoja_minerales;
    IconosObjetos iconos;
    ContadorCantidades contador_cantidades;
    GestorAudio& audio;

    EscenaMundo escena;
    GestorPaneles paneles;
    HudJuego hud;
    PanelChat panel_chat;

    InventarioDTO inventario_local{};
    int slot_seleccionado;

    std::uint32_t dia_actual;
    std::uint8_t hora_actual;
    std::uint8_t minuto_actual;

    TeclasMovimiento teclas;
    TraductorClick traductor;

    std::vector<AccionCliente> acciones_pendientes;
    TipoPantalla siguiente = TipoPantalla::NINGUNA;

    void procesar_mensaje(const MensajeServidor& mensaje);
    void procesar_eventos();
    bool procesar_evento_de_chat(const SDL_Event& evento);
    void procesar_notificacion(const NotificacionMensaje& notificacion);

    void mostrar_chat(const MensajeChat& chat);
    void mostrar_codigo_multiplayer(const CodigoMultiplayerMensaje& mensaje);

    void detener_jugador_local();
    void seleccionar_slot(int slot);

    int contar_objetos(const InventarioDTO& inventario, TipoObjeto tipo) const;
    void reproducir_sonido_recoleccion(const InventarioDTO& inventario_nuevo);

public:
    explicit PantallaJuego(GestorAudio& gestor_audio);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;

    void actualizar_animales(const std::vector<AnimalDTO>& nuevos) override;
    void dibujar() override;
};

#endif
