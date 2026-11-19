#include "pantalla_juego.h"

#include <queue>
#include <utility>
#include <variant>
#include <algorithm>
#include <iostream>
#include <optional>

PantallaJuego::PantallaJuego():
    ventana(NOMBRE_VENTANA, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
        ANCHO_VENTANA, ALTO_VENTANA, SDL_WINDOW_RESIZABLE),
    renderizador(ventana, -1, SDL_RENDERER_SOFTWARE),
    textura_pico(renderizador, "client/Assets/Misc/pickaxe.png"),
    textura_espada(renderizador, "client/Assets/Misc/sword.png"),
    textura_pala(renderizador, "client/Assets/Misc/shovel.png"),
    textura_misc(renderizador, "client/Assets/Misc/town.png"),
    textura_reloj_arena(renderizador, "client/Assets/Misc/sandtimer.png"),
    textura_cultivos(renderizador, "client/Assets/Farm/Crops/Spring Crops.png"),
    enemigos(renderizador),
    renderizador_mapa(renderizador),
    jugadores_visuales(renderizador),
    items(renderizador),
    objetos(renderizador),
    hud_oro(renderizador),
    panel_chat(renderizador),
    panel_fin_dia(renderizador),
    hud_reloj(renderizador),
    id_jugador_local(0),
    slot_seleccionado(CASILLERO_INICIAL_ESPADA),
    fin_de_dia(false),
    dia_actual(0),
    hora_actual(0),
    minuto_actual(0) {}

TipoPantalla PantallaJuego::pedido_cambio_pantalla() const { return siguiente; }

void PantallaJuego::procesar_mensaje(const MensajeServidor& mensaje) {
    if (const JugadorCreadoMensaje* creado = std::get_if<JugadorCreadoMensaje>(&mensaje)) {
        id_jugador_local = creado->id_jugador;
        establecer_mapa(creado->mapa);
        actualizar_inventario(creado->inventario);
    } else if (const JuegoSnapshot* snapshot = std::get_if<JuegoSnapshot>(&mensaje)) {
        actualizar_jugadores(snapshot->jugadores);
        actualizar_enemigos(snapshot->enemigos);
        actualizar_proyectiles(snapshot->proyectiles);
        actualizar_dia(snapshot->dia_actual);
        actualizar_hora(snapshot->hora_actual, snapshot->minuto_actual);
    } else if (const AccionRealizadaMensaje* accion =
                       std::get_if<AccionRealizadaMensaje>(&mensaje)) {
        registrar_accion(*accion);
    } else if (const InventarioActualizadoMensaje* inventario =
                       std::get_if<InventarioActualizadoMensaje>(&mensaje)) {
        actualizar_inventario(inventario->inventario);
    } else if (const ObjetoAgregadoMensaje* agregado =
                       std::get_if<ObjetoAgregadoMensaje>(&mensaje)) {
        agregar_objeto(*agregado);
    } else if (const ObjetoActualizadoMensaje* actualizado =
                       std::get_if<ObjetoActualizadoMensaje>(&mensaje)) {
        actualizar_objeto(*actualizado);
    } else if (const ObjetoEliminadoMensaje* eliminado =
                       std::get_if<ObjetoEliminadoMensaje>(&mensaje)) {
        eliminar_objeto(eliminado->id_objeto);
    } else if (const FinDiaMensaje* fin = std::get_if<FinDiaMensaje>(&mensaje)) {
        mostrar_fin_de_dia(fin->motivo);
    } else if (const MensajeChat* chat = std::get_if<MensajeChat>(&mensaje)) {
        mostrar_chat(*chat);
    } else if (const CambioMapaMensaje* cambio = std::get_if<CambioMapaMensaje>(&mensaje)) {
        cambiar_mapa(*cambio);
    }
}

void PantallaJuego::procesar_eventos() {
    SDL_Event evento;
    while (SDL_PollEvent(&evento)) {
        if (evento.type == SDL_QUIT) {
            siguiente = TipoPantalla::SALIR;
            return;
        }
        if (procesar_evento_de_chat(evento)) {
            continue; 
        }
        if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_ESCAPE) {
            siguiente = TipoPantalla::SALIR;
            return;
        }
        if (fin_de_dia) {
            if (const std::optional<AccionCliente> accion = panel_fin_dia.procesar_evento(evento)) {
                acciones_pendientes.push_back(*accion);
            }
            continue;
        }
        if (const std::optional<AccionCliente> accion = teclas.traducir(evento)) {
            acciones_pendientes.push_back(*accion);
        }
        if (const std::optional<AccionCliente> accion = traductor.traducir(evento, get_camara())) {
            acciones_pendientes.push_back(*accion);
        }
        seleccionar_slot(traductor.get_casillero());
    }
}

// true si el chat estaba escribiendo o acaba de abrirse con este evento
bool PantallaJuego::procesar_evento_de_chat(const SDL_Event& evento) {
    
    const bool tenia_el_foco = panel_chat.esta_escribiendo();
    
    if (const std::optional<AccionCliente> accion =
            panel_chat.procesar_evento(evento, !fin_de_dia)) {
        acciones_pendientes.push_back(*accion);
    }

    if (!tenia_el_foco && panel_chat.esta_escribiendo()) {
        teclas.reiniciar();
        acciones_pendientes.push_back(DetenerMovimientoMensaje{});
    }

    return tenia_el_foco || panel_chat.esta_escribiendo();
}

// Actualiza las animaciones y el estado visual de la partida
std::vector<AccionCliente> PantallaJuego::actualizar(std::queue<MensajeServidor> mensajes) {
    while (!mensajes.empty()) {
        procesar_mensaje(mensajes.front());
        mensajes.pop();
    }

    procesar_eventos();

    enemigos.avanzar(SEGUNDOS_POR_FRAME);
    jugadores_visuales.avanzar(SEGUNDOS_POR_FRAME);
    items.avanzar(SEGUNDOS_POR_FRAME);
    objetos.avanzar(SEGUNDOS_POR_FRAME);
    renderizador_mapa.avanzar(SEGUNDOS_POR_FRAME);
    panel_chat.avanzar(SEGUNDOS_POR_FRAME);

    std::vector<AccionCliente> acciones;
    acciones.swap(acciones_pendientes);
    return acciones;
}

void PantallaJuego::mostrar_chat(const MensajeChat& chat) { 
    panel_chat.agregar_mensaje(chat); 
}

void PantallaJuego::mostrar_fin_de_dia(const std::string& motivo) {
    fin_de_dia = true;
    teclas.reiniciar(); 
    panel_fin_dia.mostrar(motivo);
}

void PantallaJuego::actualizar_dia(std::uint32_t dia) {
    if (dia_actual != 0 && dia > dia_actual) {
        fin_de_dia = false;
        panel_fin_dia.ocultar();
    }

    dia_actual = dia;
}

void PantallaJuego::actualizar_hora(std::uint8_t hora, std::uint8_t minuto) {
    hora_actual = hora;
    minuto_actual = minuto;
}

void PantallaJuego::dibujar_fin_de_dia() {
    if (!fin_de_dia) {
        return;
    }

    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(SDL2pp::Color(COLOR_NEGRO, ALPHA_PANTALLA_FIN_DIA));
    renderizador.FillRect(SDL2pp::Rect(0, 0, ventana.x, ventana.y));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);
    
    const SDL2pp::Point icono = textura_reloj_arena.GetSize();
    const int ancho_icono = icono.x * ESCALA_ICONO_RELOJ_ARENA;
    const int alto_icono = icono.y * ESCALA_ICONO_RELOJ_ARENA;
    
    renderizador.Copy(textura_reloj_arena, SDL2pp::NullOpt,
    SDL2pp::Rect((ventana.x - ancho_icono) / 2, (ventana.y - alto_icono) / 2, ancho_icono, alto_icono));

    panel_fin_dia.dibujar();
}

// La cámara centra al jugador local en la ventana sin salirse del mapa
SDL2pp::Point PantallaJuego::get_camara() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const SDL2pp::Point mundo = renderizador_mapa.tamanio_en_pixeles();

    SDL2pp::Point camara(0, 0);

    for (const JugadorDTO& jugador: jugadores) {
        if (jugador.id == id_jugador_local) {
            // El hitbox del servidor es de 12x14.
            // El centro está en (x + 6, y + 7).
            camara.x = static_cast<int>((jugador.x + MITAD_ANCHO_HITBOX_JUGADOR) * ESCALA_MUNDO) - ventana.x / 2;

            camara.y = static_cast<int>((jugador.y + MITAD_ALTO_HITBOX_JUGADOR) * ESCALA_MUNDO) - ventana.y / 2;
        }
    }

    camara.x = std::clamp(camara.x, 0, std::max(0, mundo.x - ventana.x));
    camara.y = std::clamp(camara.y, 0, std::max(0, mundo.y - ventana.y));

    return camara;
}

void PantallaJuego::actualizar_jugadores(
    const std::vector<JugadorDTO>& nuevos_jugadores) {

    jugadores = nuevos_jugadores;

    jugadores_visuales.sincronizar(nuevos_jugadores);
}

void PantallaJuego::actualizar_enemigos(const std::vector<EnemigoDTO>& nuevos) {

    enemigos.sincronizar(nuevos);
}

void PantallaJuego::actualizar_proyectiles(const std::vector<ProyectilDTO>& nuevos) {

    proyectiles = nuevos;
}

// El id puede ser de un jugador o de un enemigo.
void PantallaJuego::registrar_accion(const AccionRealizadaMensaje& accion) {

    enemigos.reaccionar(accion.id, accion.accion);

    jugadores_visuales.reaccionar(accion.id, accion.accion, accion.direccion);
}

void PantallaJuego::establecer_mapa(const MapaDatosDTO& nuevo) {
    renderizador_mapa.establecer_mapa(nuevo);
}

void PantallaJuego::cambiar_mapa(const CambioMapaMensaje& cambio) {
    establecer_mapa(cambio.mapa);
    objetos.limpiar();
    items.limpiar();
    proyectiles.clear();
}

void PantallaJuego::actualizar_inventario(const InventarioDTO& inventario) {

    inventario_local = inventario;
}

void PantallaJuego::seleccionar_slot(int slot) {
    if (slot >= 0 && slot < INVENTARIO_JUGADOR_CAPACIDAD) {
        slot_seleccionado = slot;
    }
}

void PantallaJuego::actualizar_objeto(const ObjetoActualizadoMensaje& mensaje) {

    objetos.actualizar(mensaje);
}

void PantallaJuego::agregar_objeto(const ObjetoAgregadoMensaje& mensaje) {

    items.agregar(mensaje);
    objetos.agregar(mensaje);
}

void PantallaJuego::eliminar_objeto(std::uint32_t id) {
    items.eliminar(id);
    objetos.eliminar(id);
}

void PantallaJuego::dibujar_proyectiles(const SDL2pp::Point& camara) {
    for (const ProyectilDTO& proyectil: proyectiles) {
        if (proyectil.tipo == TipoLlama::AZUL) {
            renderizador.SetDrawColor(SDL2pp::Color(COLOR_LLAMA_AZUL, ALPHA_OPACO));
        } else {
            renderizador.SetDrawColor(SDL2pp::Color(COLOR_LLAMA_VERDE, ALPHA_OPACO));
        }
        renderizador.FillRect(
            SDL2pp::Rect(static_cast<int>(proyectil.x * ESCALA_MUNDO) - camara.x,
            static_cast<int>(proyectil.y * ESCALA_MUNDO) - camara.y,
            LADO_PROYECTIL_PANTALLA, LADO_PROYECTIL_PANTALLA));
    }
}

// Barras de vida y energía solo del jugador local
void PantallaJuego::dibujar_barras() {
    for (const JugadorDTO& jugador: jugadores) {
        if (jugador.id != id_jugador_local) {
            continue;
        }

        const int ancho_vida = std::min(ANCHO_BARRA_MAXIMA,
            jugador.vida * ANCHO_BARRA_MAXIMA / jugador.vida_maxima);
        
        const int ancho_energia =
            std::min(ANCHO_BARRA_MAXIMA, jugador.energia * ANCHO_BARRA_MAXIMA / jugador.energia_maxima);
       
        renderizador.SetDrawColor(SDL2pp::Color(COLOR_BARRA_VIDA, ALPHA_OPACO));
        renderizador.FillRect(SDL2pp::Rect(BARRA_X, BARRA_VIDA_Y, ancho_vida, BARRA_ALTO));
        renderizador.SetDrawColor(SDL2pp::Color(COLOR_BARRA_ENERGIA, ALPHA_OPACO));
        renderizador.FillRect(SDL2pp::Rect(BARRA_X, BARRA_ENERGIA_Y, ancho_energia, BARRA_ALTO));
        
        hud_oro.dibujar(jugador.oro);
    }
}

void PantallaJuego::dibujar_inventario() {
    const int cantidad_slots = INVENTARIO_JUGADOR_CAPACIDAD;
    const int ancho_barra = cantidad_slots * INVENTARIO_TAMANIO_CASILLERO +
        (cantidad_slots - 1) * INVENTARIO_SEPARACION;

    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const int inicio_x = (ventana.x - ancho_barra) / 2;
    const int inicio_y = ventana.y - INVENTARIO_TAMANIO_CASILLERO - 2 * INVENTARIO_MARGEN;

    const SDL2pp::Rect fondo(inicio_x - INVENTARIO_MARGEN, inicio_y - INVENTARIO_MARGEN,
        ancho_barra + INVENTARIO_MARGEN * 2, INVENTARIO_TAMANIO_CASILLERO + INVENTARIO_MARGEN * 2);
    
    renderizador.SetDrawColor(COLOR_MADERA_OSCURA, ALPHA_OPACO);
    renderizador.FillRect(fondo);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA, ALPHA_OPACO);
    renderizador.DrawRect(fondo);

    for (int i = 0; i < cantidad_slots; i++) {

        const int x = inicio_x + i * (INVENTARIO_TAMANIO_CASILLERO + INVENTARIO_SEPARACION);
        const SDL2pp::Rect slot(x, inicio_y, INVENTARIO_TAMANIO_CASILLERO, INVENTARIO_TAMANIO_CASILLERO);

        renderizador.SetDrawColor(COLOR_CASILLERO, ALPHA_OPACO);
        renderizador.FillRect(slot);

        if (i == slot_seleccionado) {
            renderizador.SetDrawColor(COLOR_CASILLERO_SELECCIONADO, ALPHA_OPACO);
        } else {
            renderizador.SetDrawColor(COLOR_MADERA_OSCURA, ALPHA_OPACO);
        }

        renderizador.DrawRect(slot);

        if (static_cast<std::size_t>(i) >= inventario_local.casilleros.size()) {
            continue;
        }
        
        const CasilleroDTO& casillero = inventario_local.casilleros[i];
        
        if (!casillero.esta_vacio) {
            dibujar_objeto(casillero.objeto,
                SDL2pp::Rect(x + INVENTARIO_RELLENO_ICONO, inicio_y + INVENTARIO_RELLENO_ICONO, INVENTARIO_LADO_ICONO, INVENTARIO_LADO_ICONO));
        }
    }
}

void PantallaJuego::dibujar_objeto(TipoObjeto objeto, const SDL2pp::Rect& destino) {

    switch (objeto) {
        case TipoObjeto::PICO:
            renderizador.Copy(textura_pico, SDL2pp::Rect(0, 0, 13, 13), destino);
            break;

        case TipoObjeto::REGADERA:
            renderizador.Copy(textura_misc, SDL2pp::Rect(672, 704, 16, 16), destino);
            break;

        case TipoObjeto::PALA:
            renderizador.Copy(textura_pala, SDL2pp::Rect(0, 0, 14, 14), destino);
            break;

        case TipoObjeto::ESPADA:
            renderizador.Copy(textura_espada, SDL2pp::Rect(0, 0, 14, 14), destino);
            break;
        
        case TipoObjeto::SEMILLA_FRUTILLA:
            renderizador.Copy(textura_cultivos, SDL2pp::Rect(112, 16, 16, 16), destino);
            break;
            
        case TipoObjeto::SEMILLA_CEBOLLA_VERDEO:
            renderizador.Copy(textura_cultivos, SDL2pp::Rect(112, 48, 16, 16), destino);
            break;
            
        case TipoObjeto::SEMILLA_PAPA:
            renderizador.Copy(textura_cultivos, SDL2pp::Rect(112, 80, 16, 16), destino);
            break;
            
        case TipoObjeto::SEMILLA_CALABAZA:
            renderizador.Copy(textura_cultivos, SDL2pp::Rect(112, 112, 16, 16), destino);
            break;

        default:
            // Todavía no hay sprite para los demás objetos
            break;
    }
}

// Orden de capas: suelo, decoración, objetos, personajes, techos e interfaz
void PantallaJuego::dibujar() {
    renderizador.SetDrawColor(SDL2pp::Color(COLOR_NEGRO, ALPHA_OPACO));
    renderizador.Clear();

    const SDL2pp::Point camara = get_camara();

    renderizador_mapa.dibujar_suelo(camara);
    renderizador_mapa.dibujar_decoracion(camara);

    objetos.dibujar(camara);
    items.dibujar(camara);
    jugadores_visuales.dibujar(camara);
    enemigos.dibujar(camara);

    dibujar_proyectiles(camara);

    renderizador_mapa.dibujar_techo(camara);

    dibujar_barras();
    
    if (dia_actual != 0) {
        hud_reloj.dibujar(dia_actual, hora_actual, minuto_actual);
    }

    panel_chat.dibujar();
    dibujar_inventario();
    dibujar_fin_de_dia();

    renderizador.Present();
}
