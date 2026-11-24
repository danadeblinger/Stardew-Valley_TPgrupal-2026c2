#ifndef PANTALLA_JUEGO_H
#define PANTALLA_JUEGO_H

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "client/audio/gestor_audio.h"
#include "client/chat/panel_chat.h"
#include "client/contador_cantidades.h"
#include "client/entrada/teclas_movimiento.h"
#include "client/entrada/traductor_click.h"
#include "client/sprites/hoja_minerales.h"
#include "client/sprites/iconos_objetos.h"
#include "client/sprites/renderizador_enemigos.h"
#include "client/sprites/renderizador_items.h"
#include "client/sprites/renderizador_jugadores.h"
#include "client/sprites/renderizador_mapa.h"
#include "client/sprites/renderizador_objetos.h"
#include "client/sprites/renderizador_animales.h"
#include "client/sprites/renderizador_proyectiles.h"
#include "client/sprites/renderizador_sangre.h"
#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "panel_regalo.h"
#include "panel_fin_dia.h"
#include "hud_reloj.h"
#include "hud_oro.h"
#include "pantalla.h"
#include "panel_dormir.h"
#include "panel_felicitaciones.h"
#include "panel_mapa_general.h"

class PantallaJuego: public Pantalla {
private:
    SDL2pp::Window ventana;
    SDL2pp::Renderer renderizador;
    SDL2pp::Texture textura_reloj_arena;

    HojaMinerales hoja_minerales;
    IconosObjetos iconos;
    ContadorCantidades contador_cantidades;

    RenderizadorEnemigos enemigos;
    RenderizadorAnimales animales;
    RenderizadorMapa renderizador_mapa;
    RenderizadorJugadores jugadores_visuales;
    RenderizadorItems items;
    RenderizadorObjetos objetos;
    RenderizadorSangre sangre;
    RenderizadorProyectiles llamas;

    SDL2pp::Texture icono_vida;
    SDL2pp::Texture icono_energia;
    
    HudOro hud_oro;
    PanelChat panel_chat;
    PanelFinDia panel_fin_dia;
    PanelRegalo panel_regalo;
    PanelFelicitaciones panel_felicitaciones;
    PanelDormir panel_dormir;
    PanelMapaGeneral panel_mapa_general;
    GestorAudio audio;
    HudReloj hud_reloj;

    std::vector<JugadorDTO> jugadores;
    std::map<std::uint32_t, std::string> nombres_jugadores;
    std::map<std::uint32_t, TipoEnemigo> tipos_enemigos;

    InventarioDTO inventario_local{};

    std::uint32_t id_jugador_local;
    std::string mapa_jugador_local;
    int slot_seleccionado;
    bool fin_de_dia;
    std::uint32_t dia_actual;
    std::uint8_t hora_actual;
    std::uint8_t minuto_actual;

    TeclasMovimiento teclas;
    TraductorClick traductor;
    std::vector<AccionCliente> acciones_pendientes;
    TipoPantalla siguiente = TipoPantalla::NINGUNA;
    float segundos_hasta_paso = 0;

    // Entrada: mensajes del servidor y eventos SDL de la propia ventana
    void procesar_mensaje(const MensajeServidor& mensaje);
    void procesar_eventos();
    bool procesar_evento_de_chat(const SDL_Event& evento);

    // Estado visual
    void actualizar_jugadores(const std::vector<JugadorDTO>& nuevos_jugadores);
    void actualizar_enemigos(const std::vector<EnemigoDTO>& nuevos);
    void actualizar_proyectiles(const std::vector<ProyectilDTO>& nuevos);
    void actualizar_dia(std::uint32_t dia);
    void actualizar_hora(std::uint8_t hora, std::uint8_t minuto);
    void agregar_objeto(const ObjetoAgregadoMensaje& mensaje);
    void actualizar_objeto(const ObjetoActualizadoMensaje& mensaje);
    void eliminar_objeto(std::uint32_t id);
    void registrar_accion(const AccionRealizadaMensaje& accion);
    void establecer_mapa(const MapaDatosDTO& nuevo);
    void cambiar_mapa(const CambioMapaMensaje& cambio);
    void actualizar_inventario(const InventarioDTO& inventario);
    void mostrar_fin_de_dia(const std::string& motivo);
    void mostrar_chat(const MensajeChat& chat);
    void mostrar_felicitaciones();
    void mostrar_codigo_multiplayer(const CodigoMultiplayerMensaje& mensaje);
    void mostrar_regalo(const RegaloRecibidoMensaje& regalo);
    void mostrar_resultado_regalo(const ResultadoRegaloMensaje& resultado);
    void mostrar_oferta_dormir();

    void seleccionar_slot(int slot);
    SDL2pp::Point get_camara() const;

    void dibujar_barras();
    void dibujar_inventario();
    void dibujar_fin_de_dia();

    bool jugador_local_se_mueve() const;
    void actualizar_pasos();

    int eje_de_camara(int centro_jugador, int tamanio_ventana, int tamanio_mundo) const;

    std::optional<TipoEnemigo> tipo_de_enemigo(std::uint32_t id) const;

public:
    PantallaJuego();

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void actualizar_animales(const std::vector<AnimalDTO>& nuevos) override;
    void dibujar() override;
};

#endif
