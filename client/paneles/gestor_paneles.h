#ifndef GESTOR_PANELES_H
#define GESTOR_PANELES_H

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "client/audio/gestor_audio.h"
#include "client/chat/panel_chat.h"
#include "client/hud/contador_cantidades.h"
#include "client/paneles/panel_cofre.h"
#include "client/paneles/panel_configuracion.h"
#include "client/paneles/panel_dormir.h"
#include "client/paneles/panel_felicitaciones.h"
#include "client/paneles/panel_fin_dia.h"
#include "client/paneles/panel_mapa_general.h"
#include "client/paneles/panel_regalo.h"
#include "client/sprites/base/iconos_objetos.h"
#include "common/common_dtos.h"
#include "common/common_mensajes.h"

struct ResultadoEventosPaneles {
    bool consumido = false;
    bool volver_al_titulo = false;
    std::optional<AccionCliente> accion;
    bool salir = false;
};

class GestorPaneles {
private:
    PanelFinDia panel_fin_dia;
    PanelRegalo panel_regalo;
    PanelFelicitaciones panel_felicitaciones;
    PanelDormir panel_dormir;
    PanelCofre panel_cofre;
    PanelMapaGeneral panel_mapa_general;
    PanelConfiguracion panel_configuracion;

    std::map<std::uint32_t, std::string> nombres_jugadores;
    std::uint32_t id_jugador_local;

    bool fin_de_dia;
    std::uint32_t dia_actual;

public:
    GestorPaneles(SDL2pp::Renderer& renderizador, IconosObjetos& iconos,
                  ContadorCantidades& contador_cantidades, GestorAudio& audio);

    GestorPaneles(const GestorPaneles&) = delete;
    GestorPaneles& operator=(const GestorPaneles&) = delete;

    bool esta_en_fin_de_dia() const;

    void set_id_jugador_local(std::uint32_t id);

    void actualizar_ubicaciones(const std::vector<JugadorDTO>& jugadores);

    void registrar_nombre_jugador(std::uint32_t id, const std::string& nombre);
    void sincronizar_dia(std::uint32_t dia, GestorAudio& audio);

    void mostrar_fin_de_dia(const std::string& motivo, GestorAudio& audio);
    void mostrar_regalo(const RegaloRecibidoMensaje& regalo, GestorAudio& audio);
    void mostrar_resultado_regalo(const ResultadoRegaloMensaje& resultado, PanelChat& panel_chat,
                                  GestorAudio& audio);
    void mostrar_felicitaciones(GestorAudio& audio);
    void mostrar_oferta_dormir();
    void mostrar_cofre(const CofreDTO& cofre, GestorAudio& audio);

    ResultadoEventosPaneles procesar_evento_previo_chat(const SDL_Event& evento);
    ResultadoEventosPaneles procesar_evento_posterior_chat(const SDL_Event& evento,
                                                           const InventarioDTO& inventario_jugador,
                                                           GestorAudio& audio);

    void dibujar_fin_de_dia_sobre_overlay();
    void dibujar_modales();
};

#endif
