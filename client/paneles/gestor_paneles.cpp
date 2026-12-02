#include "gestor_paneles.h"

#include <vector>

#include "common/common_constantes.h"

GestorPaneles::GestorPaneles(SDL2pp::Renderer& renderizador, IconosObjetos& iconos,
                             ContadorCantidades& contador_cantidades, GestorAudio& audio):
        panel_fin_dia(renderizador),
        panel_regalo(renderizador, iconos),
        panel_felicitaciones(renderizador),
        panel_dormir(renderizador),
        panel_cofre(renderizador, iconos, contador_cantidades),
        panel_mapa_general(renderizador),
        panel_configuracion(renderizador, audio),
        id_jugador_local(0),
        fin_de_dia(false),
        dia_actual(0) {}

void GestorPaneles::set_id_jugador_local(std::uint32_t id) { id_jugador_local = id; }


void GestorPaneles::actualizar_ubicaciones(const std::vector<JugadorDTO>& jugadores) {
    panel_mapa_general.actualizar_ubicaciones(jugadores);
}

bool GestorPaneles::esta_en_fin_de_dia() const { return fin_de_dia; }

void GestorPaneles::registrar_nombre_jugador(std::uint32_t id, const std::string& nombre) {
    nombres_jugadores[id] = nombre;
}

void GestorPaneles::sincronizar_dia(std::uint32_t dia, GestorAudio& audio) {
    if (dia_actual != 0 && dia > dia_actual) {
        fin_de_dia = false;
        panel_fin_dia.ocultar();
        audio.detener_fin_dia();
        audio.reanudar_musica();
    }
    dia_actual = dia;
}

void GestorPaneles::mostrar_fin_de_dia(const std::string& motivo, GestorAudio& audio) {
    fin_de_dia = true;
    panel_fin_dia.mostrar(motivo);
    audio.pausar_musica();
    audio.iniciar_fin_dia();
}

void GestorPaneles::mostrar_regalo(const RegaloRecibidoMensaje& regalo, GestorAudio& audio) {
    audio.reproducir(EfectoSonido::RECIBIR_REGALO);
    const auto it = nombres_jugadores.find(regalo.id_origen);
    const std::string nombre =
            (it != nombres_jugadores.end()) ? it->second : NOMBRE_JUGADOR_DESCONOCIDO;
    panel_regalo.mostrar(regalo, nombre);
}

void GestorPaneles::mostrar_resultado_regalo(const ResultadoRegaloMensaje& resultado,
                                             PanelChat& panel_chat, GestorAudio& audio) {

    if (resultado.aceptado) {
        audio.reproducir(EfectoSonido::REGALAR);
    }

    const std::string texto = resultado.nombre_destinatario +
                              (resultado.aceptado ? MSG_REGALO_ACEPTADO : MSG_REGALO_RECHAZADO);

    panel_chat.agregar_mensaje(MensajeChat{TipoChat::SISTEMA, EMISOR_REGALO, texto});

    if (const std::optional<EfectoSonido> efecto = audio.efecto_de_chat(TipoChat::SISTEMA)) {
        audio.reproducir(*efecto);
    }
}

void GestorPaneles::mostrar_felicitaciones(GestorAudio& audio) {
    panel_felicitaciones.mostrar();
    audio.detener_musica();
    audio.reproducir(EfectoSonido::VICTORIA);
}

void GestorPaneles::mostrar_oferta_dormir() { panel_dormir.mostrar(); }

void GestorPaneles::mostrar_cofre(const CofreDTO& cofre, GestorAudio& audio) {
    panel_cofre.mostrar(cofre);
    audio.reproducir(EfectoSonido::ABRIR_COFRE);
}

ResultadoEventosPaneles GestorPaneles::procesar_evento_previo_chat(const SDL_Event& evento) {
    if (panel_felicitaciones.esta_visible()) {
        const bool volver = panel_felicitaciones.procesar_evento(evento);
        return ResultadoEventosPaneles{true, volver, std::nullopt, false};
    }

    const ResultadoConfiguracion settings = panel_configuracion.procesar_evento(evento);
    if (settings.consumido) {
        ResultadoEventosPaneles resultado;
        resultado.consumido = true;
        switch (settings.orden) {
            case OrdenConfiguracion::ABRIO_MENU:
                resultado.accion = DetenerMovimientoMensaje{};
                break;
            case OrdenConfiguracion::PEDIR_CODIGO:
                resultado.accion = GenerarCodigoMultiplayerMensaje{};
                break;
            case OrdenConfiguracion::VOLVER_AL_TITULO:
                resultado.volver_al_titulo = true;
                break;
            case OrdenConfiguracion::SALIR:
                resultado.salir = true;
                break;
            case OrdenConfiguracion::NINGUNA:
                break;
        }
        return resultado;
    }

    return ResultadoEventosPaneles{};
}

ResultadoEventosPaneles GestorPaneles::procesar_evento_posterior_chat(
        const SDL_Event& evento, const InventarioDTO& inventario_jugador, GestorAudio& audio) {

    if (panel_dormir.esta_visible()) {
        return ResultadoEventosPaneles{true, false, panel_dormir.procesar_evento(evento), false};
    }

    if (panel_cofre.esta_visible()) {
        if (evento.type == SDL_KEYUP || evento.type == SDL_MOUSEBUTTONUP) {
            return ResultadoEventosPaneles{};
        }
        std::optional<AccionCliente> accion =
                panel_cofre.procesar_evento(evento, inventario_jugador);
        if (!panel_cofre.esta_visible() && !accion.has_value()) {
            accion = DetenerMovimientoMensaje{};
        }
        return ResultadoEventosPaneles{true, false, accion, false};
    }

    if (const std::optional<AccionCliente> accion = panel_regalo.procesar_evento(evento)) {
        return ResultadoEventosPaneles{true, false, accion, false};
    }

    if (fin_de_dia) {
        std::optional<AccionCliente> accion = panel_fin_dia.procesar_evento(evento);
        if (accion) {
            audio.detener_fin_dia();
        }
        return ResultadoEventosPaneles{true, false, accion, false};
    }

    if (panel_mapa_general.procesar_evento(evento)) {
        return ResultadoEventosPaneles{true, false, std::nullopt, false};
    }

    return ResultadoEventosPaneles{};
}

void GestorPaneles::dibujar_fin_de_dia_sobre_overlay() { panel_fin_dia.dibujar(); }

void GestorPaneles::dibujar_modales() {
    panel_regalo.dibujar();
    panel_dormir.dibujar();
    panel_cofre.dibujar();
    panel_mapa_general.dibujar(id_jugador_local);
    panel_configuracion.dibujar();
    panel_felicitaciones.dibujar();
}
