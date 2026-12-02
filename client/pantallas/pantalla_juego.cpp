#include "pantalla_juego.h"

#include <numeric>
#include <optional>
#include <queue>
#include <utility>
#include <variant>

PantallaJuego::PantallaJuego(GestorAudio& gestor_audio):
        ventana(NOMBRE_VENTANA, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ANCHO_VENTANA,
                ALTO_VENTANA, SDL_WINDOW_RESIZABLE),
        renderizador(ventana, -1, SDL_RENDERER_ACCELERATED),
        hoja_minerales(renderizador),
        iconos(renderizador, hoja_minerales),
        contador_cantidades(renderizador),
        audio(gestor_audio),
        escena(renderizador, hoja_minerales, iconos),
        paneles(renderizador, iconos, contador_cantidades, audio),
        hud(renderizador, iconos, contador_cantidades),
        panel_chat(renderizador),
        slot_seleccionado(CASILLERO_INICIAL_ESPADA),
        dia_actual(0),
        hora_actual(0),
        minuto_actual(0) {}

TipoPantalla PantallaJuego::pedido_cambio_pantalla() const { return siguiente; }

void PantallaJuego::detener_jugador_local() {
    teclas.reiniciar();
    acciones_pendientes.push_back(DetenerMovimientoMensaje{});
}

int PantallaJuego::contar_objetos(const InventarioDTO& inventario, TipoObjeto tipo) const {
    return std::accumulate(inventario.casilleros.begin(), inventario.casilleros.end(), 0,
                           [tipo](int total, const CasilleroDTO& casillero) -> int {
                               if (casillero.esta_vacio || casillero.objeto != tipo) {
                                   return total;
                               }
                               return total + casillero.cantidad;
                           });
}

void PantallaJuego::reproducir_sonido_recoleccion(const InventarioDTO& inventario_nuevo) {
    int huevos_anteriores = contar_objetos(inventario_local, TipoObjeto::HUEVO);
    int leche_anterior = contar_objetos(inventario_local, TipoObjeto::LECHE);
    int huevos_nuevos = contar_objetos(inventario_nuevo, TipoObjeto::HUEVO);
    int leche_nueva = contar_objetos(inventario_nuevo, TipoObjeto::LECHE);
    if (huevos_nuevos > huevos_anteriores) {
        audio.reproducir(EfectoSonido::GALLINA);
    }
    if (leche_nueva > leche_anterior) {
        audio.reproducir(EfectoSonido::VACA);
    }
}

void PantallaJuego::procesar_mensaje(const MensajeServidor& mensaje) {
    if (const JugadorCreadoMensaje* creado = std::get_if<JugadorCreadoMensaje>(&mensaje)) {
        escena.set_id_jugador_local(creado->id_jugador);
        escena.establecer_mapa(creado->mapa, audio);
        paneles.set_id_jugador_local(creado->id_jugador);
        inventario_local = creado->inventario;

    } else if (const JuegoSnapshot* snapshot = std::get_if<JuegoSnapshot>(&mensaje)) {
        escena.sincronizar_snapshot(*snapshot);
        paneles.actualizar_ubicaciones(snapshot->jugadores);
        paneles.sincronizar_dia(snapshot->dia_actual, audio);
        dia_actual = snapshot->dia_actual;
        hora_actual = snapshot->hora_actual;
        minuto_actual = snapshot->minuto_actual;

    } else if (const AccionRealizadaMensaje* accion =
                       std::get_if<AccionRealizadaMensaje>(&mensaje)) {
        escena.registrar_accion(*accion, audio);

    } else if (const InventarioActualizadoMensaje* inventario =
                       std::get_if<InventarioActualizadoMensaje>(&mensaje)) {
        reproducir_sonido_recoleccion(inventario->inventario);
        inventario_local = inventario->inventario;

    } else if (const ObjetoAgregadoMensaje* agregado =
                       std::get_if<ObjetoAgregadoMensaje>(&mensaje)) {
        escena.agregar_objeto(*agregado);

    } else if (const ObjetoActualizadoMensaje* actualizado =
                       std::get_if<ObjetoActualizadoMensaje>(&mensaje)) {
        escena.actualizar_objeto(*actualizado, audio);

    } else if (const ObjetoEliminadoMensaje* eliminado =
                       std::get_if<ObjetoEliminadoMensaje>(&mensaje)) {
        escena.eliminar_objeto(eliminado->id_objeto);

    } else if (const FinDiaMensaje* fin = std::get_if<FinDiaMensaje>(&mensaje)) {
        teclas.reiniciar();
        paneles.mostrar_fin_de_dia(fin->motivo, audio);

    } else if (const MensajeChat* chat = std::get_if<MensajeChat>(&mensaje)) {
        mostrar_chat(*chat);

    } else if (const NotificacionMensaje* notificacion =
                       std::get_if<NotificacionMensaje>(&mensaje)) {
        procesar_notificacion(*notificacion);

    } else if (const InfoJugadorMensaje* info = std::get_if<InfoJugadorMensaje>(&mensaje)) {
        paneles.registrar_nombre_jugador(info->id_jugador, info->nombre);
        escena.registrar_nombre_jugador(info->id_jugador, info->nombre);

    } else if (const RegaloRecibidoMensaje* regalo = std::get_if<RegaloRecibidoMensaje>(&mensaje)) {
        paneles.mostrar_regalo(*regalo, audio);

    } else if (const ResultadoRegaloMensaje* resultado =
                       std::get_if<ResultadoRegaloMensaje>(&mensaje)) {
        paneles.mostrar_resultado_regalo(*resultado, panel_chat, audio);

    } else if (const CodigoMultiplayerMensaje* codigo =
                       std::get_if<CodigoMultiplayerMensaje>(&mensaje)) {
        mostrar_codigo_multiplayer(*codigo);

    } else if (const CofreAbiertoMensaje* cofre = std::get_if<CofreAbiertoMensaje>(&mensaje)) {
        detener_jugador_local();
        paneles.mostrar_cofre(cofre->cofre, audio);

    } else if (std::get_if<JuegoCompletadoMensaje>(&mensaje) != nullptr) {
        detener_jugador_local();
        paneles.mostrar_felicitaciones(audio);

    } else if (std::get_if<OfrecerDormirMensaje>(&mensaje) != nullptr) {
        detener_jugador_local();
        paneles.mostrar_oferta_dormir();
    } else if (const CambioMapaMensaje* cambio = std::get_if<CambioMapaMensaje>(&mensaje)) {
        escena.cambiar_mapa(*cambio, audio);
    }
}

void PantallaJuego::procesar_eventos() {
    SDL_Event evento;
    while (SDL_PollEvent(&evento)) {
        if (evento.type == SDL_QUIT) {
            siguiente = TipoPantalla::SALIR;
            return;
        }
        const ResultadoEventosPaneles previo = paneles.procesar_evento_previo_chat(evento);
        if (previo.consumido) {
            if (previo.volver_al_titulo) {
                siguiente = TipoPantalla::TITULO;
                return;
            }
            if (previo.salir) {
                siguiente = TipoPantalla::SALIR;
                return;
            }
            if (previo.accion) {
                if (std::holds_alternative<DetenerMovimientoMensaje>(*previo.accion)) {
                    teclas.reiniciar();
                }
                acciones_pendientes.push_back(*previo.accion);
            }
            continue;
        }

        if (procesar_evento_de_chat(evento)) {
            continue;
        }

        const ResultadoEventosPaneles posterior =
                paneles.procesar_evento_posterior_chat(evento, inventario_local, audio);
        if (posterior.consumido) {
            if (posterior.accion) {
                if (std::holds_alternative<DetenerMovimientoMensaje>(*posterior.accion)) {
                    teclas.reiniciar();
                }
                acciones_pendientes.push_back(*posterior.accion);
            }
            continue;
        }

        if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_ESCAPE) {
            siguiente = TipoPantalla::SALIR;
            return;
        }

        // traduce las teclas en movimiento
        if (const std::optional<AccionCliente> accion = teclas.traducir(evento)) {
            acciones_pendientes.push_back(*accion);
        }

        // traduce el click del mouse y la seleccion de herramientas
        if (const std::optional<AccionCliente> accion =
                    traductor.traducir(evento, escena.get_camara())) {
            acciones_pendientes.push_back(*accion);
        }

        seleccionar_slot(traductor.get_casillero());
    }
}

bool PantallaJuego::procesar_evento_de_chat(const SDL_Event& evento) {
    const bool tenia_el_foco = panel_chat.esta_escribiendo();

    if (const std::optional<AccionCliente> accion =
                panel_chat.procesar_evento(evento, !paneles.esta_en_fin_de_dia())) {
        acciones_pendientes.push_back(*accion);
    }

    const bool tiene_el_foco = panel_chat.esta_escribiendo();

    if (!tenia_el_foco && tiene_el_foco) {
        detener_jugador_local();
        audio.reproducir(EfectoSonido::ABRIR_DIALOGO_TEXTO);

    } else if (tenia_el_foco && !tiene_el_foco) {
        audio.reproducir(EfectoSonido::CERRAR_DIALOGO_TEXTO);
    }

    return tenia_el_foco || tiene_el_foco;
}

std::vector<AccionCliente> PantallaJuego::actualizar(std::queue<MensajeServidor> mensajes) {
    while (!mensajes.empty()) {
        procesar_mensaje(mensajes.front());
        mensajes.pop();
    }

    procesar_eventos();

    escena.avanzar(SEGUNDOS_POR_FRAME, audio);
    panel_chat.avanzar(SEGUNDOS_POR_FRAME);

    std::vector<AccionCliente> acciones;
    acciones.swap(acciones_pendientes);
    return acciones;
}

void PantallaJuego::actualizar_animales(const std::vector<AnimalDTO>& nuevos) {
    escena.actualizar_animales(nuevos);
}

void PantallaJuego::mostrar_chat(const MensajeChat& chat) {
    panel_chat.agregar_mensaje(chat);
    if (const std::optional<EfectoSonido> efecto = audio.efecto_de_chat(chat.tipo)) {
        audio.reproducir(*efecto);
    }
}

void PantallaJuego::mostrar_codigo_multiplayer(const CodigoMultiplayerMensaje& mensaje) {
    mostrar_chat(MensajeChat{TipoChat::SISTEMA, EMISOR_MULTIPLAYER,
                             MSG_CODIGO_MULTIPLAYER + std::to_string(mensaje.codigo)});
}

void PantallaJuego::seleccionar_slot(int slot) {
    if (slot >= 0 && slot < INVENTARIO_JUGADOR_CAPACIDAD && slot_seleccionado != slot) {
        slot_seleccionado = slot;
        audio.reproducir(EfectoSonido::CAMBIAR_ITEM_INVENTARIO);
    }
}

void PantallaJuego::procesar_notificacion(const NotificacionMensaje& notificacion) {
    std::string texto;
    switch (notificacion.notif) {
        case TipoNotificacion::NECESITA_RIEGO:
            texto = "Un cultivo necesita riego.";
            break;

        case TipoNotificacion::CULTIVO_LISTO:
            texto = "Un cultivo esta listo para cosechar.";
            break;

        case TipoNotificacion::VACA_LISTA:
            texto = "Una vaca esta lista para ser ordenada.";
            break;
    }
    mostrar_chat(MensajeChat{TipoChat::SISTEMA, "Sistema", texto});
}

void PantallaJuego::dibujar() {
    SDL_Color color = COLOR_NEGRO;
    color.a = ALPHA_OPACO;
    renderizador.SetDrawColor(color);
    renderizador.Clear();

    escena.dibujar();

    hud.dibujar(escena.get_jugadores(), escena.get_id_jugador_local(), inventario_local,
                slot_seleccionado, dia_actual, hora_actual, minuto_actual, paneles);

    panel_chat.dibujar();
    paneles.dibujar_modales();

    renderizador.Present();
}
