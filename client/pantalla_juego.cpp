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
    textura_leche(renderizador, "client/Assets/Farm/Animals/milk.png"),
    textura_huevo(renderizador, "client/Assets/Farm/Animals/egg.png"),
    enemigos(renderizador),
    animales(renderizador),
    renderizador_mapa(renderizador),
    jugadores_visuales(renderizador),
    items(renderizador),
    objetos(renderizador),
    hud_oro(renderizador),
    panel_chat(renderizador),
    id_jugador_local(0),
    slot_seleccionado(CASILLERO_INICIAL_ESPADA),
    fin_de_dia(false),
    dia_actual(0) {}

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
        actualizar_animales(snapshot->animales);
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
        if (const std::optional<AccionCliente> accion = teclas.traducir(evento)) {
            acciones_pendientes.push_back(*accion);
        }
        if (const std::optional<AccionCliente> accion = traductor.traducir(evento, get_camara())) {
            acciones_pendientes.push_back(*accion);
        }
        if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_RETURN && fin_de_dia) {
            acciones_pendientes.push_back(ConfirmarFinDiaMensaje{});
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
    animales.avanzar(SEGUNDOS_POR_FRAME);
    jugadores_visuales.avanzar(SEGUNDOS_POR_FRAME);
    items.avanzar(SEGUNDOS_POR_FRAME);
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
    std::cerr << motivo << '\n';
}

void PantallaJuego::actualizar_dia(std::uint32_t dia) {
    if (dia_actual != 0 && dia > dia_actual) {
        fin_de_dia = false;
    }

    dia_actual = dia;
}

void PantallaJuego::dibujar_fin_de_dia() {
    if (!fin_de_dia) {
        return;
    }

    const SDL2pp::Point ventana = renderizador.GetOutputSize();

    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(SDL2pp::Color(0, 0, 0, 170));
    renderizador.FillRect(SDL2pp::Rect(0, 0, ventana.x, ventana.y));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);

    const SDL2pp::Point icono = textura_reloj_arena.GetSize();

    renderizador.Copy(textura_reloj_arena, SDL2pp::NullOpt,
                      SDL2pp::Rect((ventana.x - icono.x * 2) / 2, (ventana.y - icono.y * 2) / 2,
                                   icono.x * 2, icono.y * 2));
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

void PantallaJuego::actualizar_animales(const std::vector<AnimalDTO>& nuevos) {
    animales.sincronizar(nuevos);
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
    if (slot >= 0 && slot < 9) {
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
        renderizador.SetDrawColor(proyectil.tipo == TipoLlama::AZUL ?
                                          SDL2pp::Color(60, 120, 255, 255) :
                                          SDL2pp::Color(60, 220, 90, 255));

        renderizador.FillRect(SDL2pp::Rect(static_cast<int>(proyectil.x * ESCALA_MUNDO) - camara.x,
                                           static_cast<int>(proyectil.y * ESCALA_MUNDO) - camara.y,
                                           14, 14));
    }
}

// Barras de vida y energía solo del jugador local
void PantallaJuego::dibujar_barras() {
    const int ancho_max = ANCHO_BARRA_MAXIMA;

    for (const JugadorDTO& jugador: jugadores) {
        if (jugador.id != id_jugador_local) {
            continue;
        }

        const int ancho_vida = std::min(ancho_max, jugador.vida * ancho_max / jugador.vida_maxima);

        const int ancho_energia =
                std::min(ancho_max, jugador.energia * ancho_max / jugador.energia_maxima);

        renderizador.SetDrawColor(SDL2pp::Color(200, 30, 30, 255));
        renderizador.FillRect(SDL2pp::Rect(10, 10, ancho_vida, 12));

        renderizador.SetDrawColor(SDL2pp::Color(230, 200, 30, 255));
        renderizador.FillRect(SDL2pp::Rect(10, 26, ancho_energia, 12));

        hud_oro.dibujar(jugador.oro);
    }
}

void PantallaJuego::dibujar_inventario() {
    const int cantidad_slots = 9;
    const int tamanio_slot = 48;
    const int separacion = 4;
    const int margen = 8;

    const int ancho_barra = cantidad_slots * tamanio_slot + (cantidad_slots - 1) * separacion;

    const SDL2pp::Point ventana = renderizador.GetOutputSize();

    const int inicio_x = (ventana.x - ancho_barra) / 2;
    const int inicio_y = ventana.y - tamanio_slot - 2 * margen;

    const SDL2pp::Rect fondo(inicio_x - margen, inicio_y - margen, ancho_barra + margen * 2,
                             tamanio_slot + margen * 2);

    renderizador.SetDrawColor(105, 65, 35, 255);
    renderizador.FillRect(fondo);

    renderizador.SetDrawColor(225, 185, 125, 255);
    renderizador.DrawRect(fondo);

    for (int i = 0; i < cantidad_slots; i++) {
        const int x = inicio_x + i * (tamanio_slot + separacion);

        const SDL2pp::Rect slot(x, inicio_y, tamanio_slot, tamanio_slot);

        renderizador.SetDrawColor(205, 157, 100, 255);
        renderizador.FillRect(slot);

        renderizador.SetDrawColor(i == slot_seleccionado ? SDL2pp::Color(255, 220, 0, 255) :
                                                           SDL2pp::Color(105, 65, 35, 255));

        renderizador.DrawRect(slot);

        if (static_cast<std::size_t>(i) >= inventario_local.casilleros.size()) {
            continue;
        }

        const CasilleroDTO& casillero = inventario_local.casilleros[i];

        if (!casillero.esta_vacio) {
            dibujar_objeto(casillero.objeto, SDL2pp::Rect(x + 8, inicio_y + 8, 32, 32));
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

        case TipoObjeto::LECHE:
            renderizador.Copy(textura_leche, SDL2pp::NullOpt, destino);
            break;

        case TipoObjeto::HUEVO:
            renderizador.Copy(textura_huevo, SDL2pp::NullOpt, destino);
            break;
        
        default:
            // Todavia no hay sprite para los demas objetos
            break;
    }
}

// Orden de capas: suelo, decoración, objetos, personajes, techos e interfaz
void PantallaJuego::dibujar() {
    renderizador.SetDrawColor(SDL2pp::Color(0, 0, 0, 255));
    renderizador.Clear();

    const SDL2pp::Point camara = get_camara();

    renderizador_mapa.dibujar_suelo(camara);
    renderizador_mapa.dibujar_decoracion(camara);

    objetos.dibujar(camara);
    items.dibujar(camara);
    jugadores_visuales.dibujar(camara);
    enemigos.dibujar(camara);
    animales.dibujar(get_camara());

    dibujar_proyectiles(camara);

    renderizador_mapa.dibujar_techo(camara);

    dibujar_barras();
    panel_chat.dibujar();
    dibujar_inventario();
    dibujar_fin_de_dia();

    renderizador.Present();
}
