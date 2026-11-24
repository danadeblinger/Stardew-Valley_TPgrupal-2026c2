#include "pantalla_juego.h"

#include <optional>
#include <queue>
#include <utility>
#include <variant>

PantallaJuego::PantallaJuego():
    ventana(NOMBRE_VENTANA, SDL_WINDOWPOS_UNDEFINED, 
        SDL_WINDOWPOS_UNDEFINED, ANCHO_VENTANA, ALTO_VENTANA, SDL_WINDOW_RESIZABLE),
    renderizador(ventana, -1, SDL_RENDERER_SOFTWARE),
    hoja_minerales(renderizador),
    iconos(renderizador, hoja_minerales),
    contador_cantidades(renderizador),
    escena(renderizador, hoja_minerales, iconos),
    hud(renderizador, iconos, contador_cantidades),
    panel_chat(renderizador),
    panel_fin_dia(renderizador),
    panel_regalo(renderizador, iconos),
    panel_felicitaciones(renderizador),
    panel_dormir(renderizador),
    slot_seleccionado(CASILLERO_INICIAL_ESPADA),
    fin_de_dia(false),
    dia_actual(0),
    hora_actual(0),
    minuto_actual(0) {}

TipoPantalla PantallaJuego::pedido_cambio_pantalla() const { return siguiente; }

void PantallaJuego::procesar_mensaje(const MensajeServidor& mensaje) {
    if (const JugadorCreadoMensaje* creado = std::get_if<JugadorCreadoMensaje>(&mensaje)) {
        escena.set_id_jugador_local(creado->id_jugador);
        escena.establecer_mapa(creado->mapa, audio);
        inventario_local = creado->inventario;
    
    } else if (const JuegoSnapshot* snapshot = std::get_if<JuegoSnapshot>(&mensaje)) {
        escena.sincronizar_snapshot(*snapshot);
        actualizar_dia(snapshot->dia_actual);
        hora_actual = snapshot->hora_actual;
        minuto_actual = snapshot->minuto_actual;
    
    } else if (const AccionRealizadaMensaje* accion =
                       std::get_if<AccionRealizadaMensaje>(&mensaje)) {
        escena.registrar_accion(*accion, audio);
    } else if (const InventarioActualizadoMensaje* inventario =
                       std::get_if<InventarioActualizadoMensaje>(&mensaje)) {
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
        mostrar_fin_de_dia(fin->motivo);
    
    } else if (const MensajeChat* chat = std::get_if<MensajeChat>(&mensaje)) {
        mostrar_chat(*chat);
    
    } else if (const CambioMapaMensaje* cambio = std::get_if<CambioMapaMensaje>(&mensaje)) {
        escena.cambiar_mapa(*cambio, audio);
    
    } else if (const InfoJugadorMensaje* info = std::get_if<InfoJugadorMensaje>(&mensaje)) {
        nombres_jugadores[info->id_jugador] = info->nombre;
    
    } else if (const RegaloRecibidoMensaje* regalo = std::get_if<RegaloRecibidoMensaje>(&mensaje)) {
        mostrar_regalo(*regalo);
    
    } else if (const ResultadoRegaloMensaje* resultado = std::get_if<ResultadoRegaloMensaje>(&mensaje)) {
        mostrar_resultado_regalo(*resultado);
    
    } else if (const CodigoMultiplayerMensaje* codigo = std::get_if<CodigoMultiplayerMensaje>(&mensaje)) {
        mostrar_codigo_multiplayer(*codigo);
    
    } else if (std::get_if<CofreAbiertoMensaje>(&mensaje) != nullptr) {
        audio.reproducir(EfectoSonido::ABRIR_COFRE);
    
    } else if (std::get_if<JuegoCompletadoMensaje>(&mensaje) != nullptr) {
        mostrar_felicitaciones();
    
    } else if (std::get_if<OfrecerDormirMensaje>(&mensaje) != nullptr) {
        mostrar_oferta_dormir();
    }
}

void PantallaJuego::procesar_eventos() {
    SDL_Event evento;
    while (SDL_PollEvent(&evento)) {
        if (evento.type == SDL_QUIT) {
            siguiente = TipoPantalla::SALIR;
            return;
        }
        
        if (panel_felicitaciones.esta_visible()) {
            if (panel_felicitaciones.procesar_evento(evento)) {
                siguiente = TipoPantalla::TITULO;
                return;
            }
            continue;
        }
        
        if (procesar_evento_de_chat(evento)) {
            continue;
        }
        
        if (panel_dormir.esta_visible()) {
            if (const std::optional<AccionCliente> accion = panel_dormir.procesar_evento(evento)) {
                acciones_pendientes.push_back(*accion);
            }
            continue;
        }
        
        if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_ESCAPE) {
            siguiente = TipoPantalla::SALIR;
            return;
        }
        
        if (const std::optional<AccionCliente> accion = panel_regalo.procesar_evento(evento)) {
            acciones_pendientes.push_back(*accion);
            continue;
        }
        
        if (fin_de_dia) {
            if (const std::optional<AccionCliente> accion = panel_fin_dia.procesar_evento(evento)) {
                acciones_pendientes.push_back(*accion);
                audio.detener_fin_dia();
            }
            continue;
        }
        
        if (const std::optional<AccionCliente> accion = teclas.traducir(evento)) {
            acciones_pendientes.push_back(*accion);
        }
        
        if (const std::optional<AccionCliente> accion =
                    traductor.traducir(evento, escena.get_camara())) {
            acciones_pendientes.push_back(*accion);
        }

        seleccionar_slot(traductor.get_casillero());
    }
}

bool PantallaJuego::procesar_evento_de_chat(const SDL_Event& evento) {
    const bool tenia_el_foco = panel_chat.esta_escribiendo();

    if (const std::optional<AccionCliente> accion = panel_chat.procesar_evento(evento, !fin_de_dia)) {
        acciones_pendientes.push_back(*accion);
    }

    const bool tiene_el_foco = panel_chat.esta_escribiendo();

    if (!tenia_el_foco && tiene_el_foco) {
        teclas.reiniciar();
        acciones_pendientes.push_back(DetenerMovimientoMensaje{});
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

void PantallaJuego::mostrar_regalo(const RegaloRecibidoMensaje& regalo) {
    audio.reproducir(EfectoSonido::RECIBIR_REGALO);
    const auto it = nombres_jugadores.find(regalo.id_origen);
    const std::string nombre = (it != nombres_jugadores.end()) ? it->second : NOMBRE_JUGADOR_DESCONOCIDO;
    panel_regalo.mostrar(regalo, nombre);
}

void PantallaJuego::mostrar_felicitaciones() {
    teclas.reiniciar();
    acciones_pendientes.push_back(DetenerMovimientoMensaje{});
    panel_felicitaciones.mostrar();
    audio.detener_musica();
    audio.reproducir(EfectoSonido::VICTORIA);
}

void PantallaJuego::mostrar_codigo_multiplayer(const CodigoMultiplayerMensaje& mensaje) {
    mostrar_chat(MensajeChat{TipoChat::SISTEMA, EMISOR_MULTIPLAYER,
        MSG_CODIGO_MULTIPLAYER + std::to_string(mensaje.codigo)});
}

void PantallaJuego::mostrar_resultado_regalo(const ResultadoRegaloMensaje& resultado) {
    if (resultado.aceptado) {
        audio.reproducir(EfectoSonido::REGALAR);
    }

    const std::string texto = resultado.nombre_destinatario +
        (resultado.aceptado ? MSG_REGALO_ACEPTADO : MSG_REGALO_RECHAZADO);
    
    mostrar_chat(MensajeChat{TipoChat::SISTEMA, EMISOR_REGALO, texto});
}

void PantallaJuego::mostrar_fin_de_dia(const std::string& motivo) {
    fin_de_dia = true;
    teclas.reiniciar();
    panel_fin_dia.mostrar(motivo);
    audio.pausar_musica();
    audio.iniciar_fin_dia();
}

void PantallaJuego::mostrar_oferta_dormir() {
    teclas.reiniciar();
    acciones_pendientes.push_back(DetenerMovimientoMensaje{});
    panel_dormir.mostrar();
}

void PantallaJuego::actualizar_dia(std::uint32_t dia) {
    if (dia_actual != 0 && dia > dia_actual) {
        fin_de_dia = false;
        panel_fin_dia.ocultar();
        audio.detener_fin_dia();
        audio.reanudar_musica();
    }
    dia_actual = dia;
}

void PantallaJuego::seleccionar_slot(int slot) {
    if (slot >= 0 && slot < INVENTARIO_JUGADOR_CAPACIDAD && slot_seleccionado != slot) {
        slot_seleccionado = slot;
        audio.reproducir(EfectoSonido::CAMBIAR_ITEM_INVENTARIO);
    }
}

void PantallaJuego::dibujar() {
    renderizador.SetDrawColor(SDL2pp::Color(COLOR_NEGRO, ALPHA_OPACO));
    renderizador.Clear();

    escena.dibujar();

    hud.dibujar(escena.get_jugadores(), escena.get_id_jugador_local(), inventario_local,
        slot_seleccionado, dia_actual, hora_actual, minuto_actual, fin_de_dia, panel_fin_dia);

    panel_chat.dibujar();
    panel_regalo.dibujar();
    panel_dormir.dibujar();
    panel_felicitaciones.dibujar();

    renderizador.Present();
}
