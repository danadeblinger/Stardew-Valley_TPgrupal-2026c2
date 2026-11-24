#ifndef PANTALLA_JUEGO_H
#define PANTALLA_JUEGO_H

#include <cstdint>
#include <map>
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
#include "client/paneles/panel_dormir.h"
#include "client/paneles/panel_felicitaciones.h"
#include "client/paneles/panel_fin_dia.h"
#include "client/paneles/panel_regalo.h"
#include "client/sprites/base/hoja_minerales.h"
#include "client/sprites/base/iconos_objetos.h"
#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "client/pantalla.h"

class PantallaJuego: public Pantalla {
private:
    SDL2pp::Window ventana;
    SDL2pp::Renderer renderizador;

    HojaMinerales hoja_minerales;
    IconosObjetos iconos;
    ContadorCantidades contador_cantidades;
    GestorAudio audio;

    EscenaMundo escena;
    HudJuego hud;

    PanelChat panel_chat;
    PanelFinDia panel_fin_dia;
    PanelRegalo panel_regalo;
    PanelFelicitaciones panel_felicitaciones;
    PanelDormir panel_dormir;

    std::map<std::uint32_t, std::string> nombres_jugadores;
    InventarioDTO inventario_local{};
    int slot_seleccionado;
    
    bool fin_de_dia;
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
    void actualizar_dia(std::uint32_t dia);
    
    void mostrar_fin_de_dia(const std::string& motivo);
    void mostrar_chat(const MensajeChat& chat);
    void mostrar_felicitaciones();
    void mostrar_codigo_multiplayer(const CodigoMultiplayerMensaje& mensaje);
    void mostrar_regalo(const RegaloRecibidoMensaje& regalo);
    void mostrar_resultado_regalo(const ResultadoRegaloMensaje& resultado);
    void mostrar_oferta_dormir();
    void seleccionar_slot(int slot);

public:
    PantallaJuego();
    
    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    
    void actualizar_animales(const std::vector<AnimalDTO>& nuevos) override;
    void dibujar() override;
};

#endif
