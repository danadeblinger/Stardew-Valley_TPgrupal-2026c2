#include "pantalla_juego.h"

#include <queue>
#include <utility>
#include <variant>
#include <algorithm>
#include <iostream>
#include <optional>

PantallaJuego::PantallaJuego():
    ventana(NOMBRE_VENTANA, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, ANCHO_VENTANA,
        ALTO_VENTANA, SDL_WINDOW_RESIZABLE),
    renderizador(ventana, -1, SDL_RENDERER_SOFTWARE),
    textura_reloj_arena(renderizador, RUTA_RELOJ_ARENA),
    hoja_minerales(renderizador),
    iconos(renderizador, hoja_minerales),
    contador_cantidades(renderizador),
    enemigos(renderizador),
    animales(renderizador),
    renderizador_mapa(renderizador),
    jugadores_visuales(renderizador),
    items(renderizador, hoja_minerales),
    objetos(renderizador, hoja_minerales, iconos),
    sangre(renderizador),
    llamas(renderizador),
    icono_vida(renderizador, RUTA_ICONO_VIDA),
    icono_energia(renderizador, RUTA_ICONO_ENERGIA),
    hud_oro(renderizador),
    panel_chat(renderizador),
    panel_fin_dia(renderizador),
    panel_regalo(renderizador, iconos),
    panel_felicitaciones(renderizador),
    panel_dormir(renderizador),
    panel_mapa_general(renderizador),
    hud_reloj(renderizador),
    id_jugador_local(0),
    mapa_jugador_local(""),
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
        panel_mapa_general.actualizar_ubicaciones(snapshot->jugadores);
        std::vector<JugadorDTO> jugadores_en_mapa;
        for (const JugadorDTO& jugador: snapshot->jugadores) {
            if (jugador.mapa == mapa_jugador_local) {
                jugadores_en_mapa.push_back(jugador);
            }
    
        }
        actualizar_jugadores(jugadores_en_mapa);
        actualizar_enemigos(snapshot->enemigos);
        actualizar_proyectiles(snapshot->proyectiles);
        actualizar_dia(snapshot->dia_actual);
        actualizar_animales(snapshot->animales);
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
    } else if (const InfoJugadorMensaje* info = std::get_if<InfoJugadorMensaje>(&mensaje)) {
        nombres_jugadores[info->id_jugador] = info->nombre;
    } else if (const RegaloRecibidoMensaje* regalo =
        std::get_if<RegaloRecibidoMensaje>(&mensaje)) {
        mostrar_regalo(*regalo);
    } else if (const ResultadoRegaloMensaje* resultado =
        std::get_if<ResultadoRegaloMensaje>(&mensaje)) {
        mostrar_resultado_regalo(*resultado);
     } else if (const CodigoMultiplayerMensaje* codigo =
        std::get_if<CodigoMultiplayerMensaje>(&mensaje)) {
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
            continue;  // con la pantalla final no se juega
        }
        if (procesar_evento_de_chat(evento)) {
            continue; 
        }
        
        if (panel_mapa_general.procesar_evento(evento)) {
            continue;
        }
            
        if (panel_dormir.esta_visible()) {
            if (const std::optional<AccionCliente> accion = panel_dormir.procesar_evento(evento)) {
               acciones_pendientes.push_back(*accion);
            }
            continue; // mientras pregunta no se juega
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
        if (const std::optional<AccionCliente> accion = traductor.traducir(evento, get_camara())) {
            acciones_pendientes.push_back(*accion);
        }
        seleccionar_slot(traductor.get_casillero());
    }
}

// true si el chat estaba escribiendo o acaba de abrirse con este evento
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
    actualizar_pasos();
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
    const std::string texto =
        resultado.nombre_destinatario +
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

// Si el mapa es mas chico que la ventana, la camara queda negativa y el mapa se ve centrado
// Si es mas grande, sigue al jugador sin salirse del mapa
int PantallaJuego::eje_de_camara(int centro_jugador, int tamanio_ventana, int tamanio_mundo) const {
    if (tamanio_mundo <= tamanio_ventana) {
        return (tamanio_mundo - tamanio_ventana) / 2;
    }
    return std::clamp(centro_jugador - tamanio_ventana / 2, 0, tamanio_mundo - tamanio_ventana);
}

SDL2pp::Point PantallaJuego::get_camara() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const SDL2pp::Point mundo = renderizador_mapa.tamanio_en_pixeles();
    SDL2pp::Point centro(mundo.x / 2, mundo.y / 2);

    for (const JugadorDTO& jugador: jugadores) {
        if (jugador.id == id_jugador_local) {
            // El hitbox del server es de 12x14, el centro esta en (x + 6, y + 7)
            centro.x = static_cast<int>((jugador.x + MITAD_ANCHO_HITBOX_JUGADOR) * ESCALA_MUNDO);
            centro.y = static_cast<int>((jugador.y + MITAD_ALTO_HITBOX_JUGADOR) * ESCALA_MUNDO);
        }
    }
    return SDL2pp::Point(eje_de_camara(centro.x, ventana.x, mundo.x),
        eje_de_camara(centro.y, ventana.y, mundo.y));
}

void PantallaJuego::actualizar_jugadores(
    const std::vector<JugadorDTO>& nuevos_jugadores) {

    jugadores = nuevos_jugadores;

    jugadores_visuales.sincronizar(nuevos_jugadores);
}

void PantallaJuego::actualizar_enemigos(const std::vector<EnemigoDTO>& nuevos) {
    for (const EnemigoDTO& enemigo: nuevos) {
        tipos_enemigos[enemigo.id] = enemigo.tipo;
    }
    enemigos.sincronizar(nuevos);
}

std::optional<TipoEnemigo> PantallaJuego::tipo_de_enemigo(std::uint32_t id) const {
    const auto it = tipos_enemigos.find(id);
    if (it == tipos_enemigos.end()) {
        return std::nullopt; 
    }
    return it->second;
}

void PantallaJuego::actualizar_animales(const std::vector<AnimalDTO>& nuevos) {
    animales.sincronizar(nuevos);
}

void PantallaJuego::actualizar_proyectiles(const std::vector<ProyectilDTO>& nuevos) {
    llamas.sincronizar(nuevos);;
}

// El id puede ser de un jugador o de un enemigo.
void PantallaJuego::registrar_accion(const AccionRealizadaMensaje& accion) {
    enemigos.reaccionar(accion.id, accion.accion);
    jugadores_visuales.reaccionar(accion.id, accion.accion, accion.direccion);
    audio.reproducir_accion(accion.accion, tipo_de_enemigo(accion.id));
}

void PantallaJuego::establecer_mapa(const MapaDatosDTO& nuevo) {
    mapa_jugador_local = nuevo.nombre;
    renderizador_mapa.establecer_mapa(nuevo);
    panel_mapa_general.registrar_dimensiones_mapa(nuevo);
    audio.tocar_musica_de_mapa(nuevo.nombre);
}

void PantallaJuego::cambiar_mapa(const CambioMapaMensaje& cambio) {
    establecer_mapa(cambio.mapa);
    enemigos.limpiar();
    tipos_enemigos.clear();
    animales.sincronizar({});
    objetos.limpiar();
    items.limpiar();
    llamas.limpiar();
}

bool PantallaJuego::jugador_local_se_mueve() const {
    const auto it = std::find_if(jugadores.begin(), jugadores.end(),
        [this](const JugadorDTO& jugador) { 
            return jugador.id == id_jugador_local; 
        }
    );
    return it != jugadores.end() && it->esta_moviendose && !it->esta_inconsciente;
}

void PantallaJuego::actualizar_pasos() {
    if (!jugador_local_se_mueve()) {
        segundos_hasta_paso = 0;
        return;
    }

    segundos_hasta_paso -= SEGUNDOS_POR_FRAME;
    if (segundos_hasta_paso <= 0) {
        audio.reproducir(EfectoSonido::PASOS);
        segundos_hasta_paso = SEGUNDOS_ENTRE_PASOS;
    }

}

void PantallaJuego::actualizar_inventario(const InventarioDTO& inventario) {

    inventario_local = inventario;
}

void PantallaJuego::seleccionar_slot(int slot) {
    if (slot >= 0 && slot < INVENTARIO_JUGADOR_CAPACIDAD && slot_seleccionado != slot) {
        slot_seleccionado = slot;
        audio.reproducir(EfectoSonido::CAMBIAR_ITEM_INVENTARIO);
    }
}

void PantallaJuego::actualizar_objeto(const ObjetoActualizadoMensaje& mensaje) {
    if (objetos.abre_un_cofre(mensaje)) {
        audio.reproducir(EfectoSonido::ABRIR_COFRE);
    }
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
        
        renderizador.Copy(icono_vida, SDL2pp::NullOpt, SDL2pp::Rect(BARRA_ICONO_X, BARRA_VIDA_Y, BARRA_ALTO, BARRA_ALTO));
        renderizador.Copy(icono_energia, SDL2pp::NullOpt, SDL2pp::Rect(BARRA_ICONO_X, BARRA_ENERGIA_Y, BARRA_ALTO, BARRA_ALTO));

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
        
        if (casillero.esta_vacio) {
            continue;
        }
        if (casillero.esta_vacio) {
            continue;
        }

        iconos.dibujar(casillero.objeto,
            SDL2pp::Rect(
                x + INVENTARIO_RELLENO_ICONO,
                inicio_y + INVENTARIO_RELLENO_ICONO,
                INVENTARIO_LADO_ICONO,
                INVENTARIO_LADO_ICONO));

        if (casillero.cantidad > 1) {
            contador_cantidades.dibujar(
                casillero.cantidad,
                x + INVENTARIO_TAMANIO_CASILLERO - INVENTARIO_MARGEN_CONTADOR,
                inicio_y + INVENTARIO_TAMANIO_CASILLERO - INVENTARIO_MARGEN_CONTADOR);
        }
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
    sangre.dibujar(jugadores, camara);
    jugadores_visuales.dibujar(camara);
    enemigos.dibujar(camara);
    animales.dibujar(get_camara());
    llamas.dibujar(camara);

    renderizador_mapa.dibujar_techo(camara);

    dibujar_barras();
    
    if (dia_actual != 0) {
        hud_reloj.dibujar(dia_actual, hora_actual, minuto_actual);
    }

    panel_chat.dibujar();
    dibujar_inventario();
    panel_regalo.dibujar();
    panel_mapa_general.dibujar(id_jugador_local);
    panel_dormir.dibujar();
    dibujar_fin_de_dia();
    panel_felicitaciones.dibujar();

    renderizador.Present();
}
