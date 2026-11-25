#include "escena_mundo.h"
#include <algorithm>

EscenaMundo::EscenaMundo(SDL2pp::Renderer& renderizador, HojaMinerales& hoja_minerales, IconosObjetos& iconos):
    renderizador(renderizador),
    renderizador_mapa(renderizador),
    jugadores_visuales(renderizador),
    enemigos(renderizador),
    animales(renderizador),
    items(renderizador, hoja_minerales),
    objetos(renderizador, hoja_minerales, iconos),
    sangre(renderizador),
    llamas(renderizador),
    id_jugador_local(0),
    segundos_hasta_paso(0) {}

void EscenaMundo::set_id_jugador_local(std::uint32_t id) { id_jugador_local = id; }

std::uint32_t EscenaMundo::get_id_jugador_local() const { return id_jugador_local; }

const std::vector<JugadorDTO>& EscenaMundo::get_jugadores() const { return jugadores; }

SDL2pp::Point EscenaMundo::get_camara() const {
    return camara.calcular_offset(renderizador.GetOutputSize(),
        renderizador_mapa.tamanio_en_pixeles(), jugadores, id_jugador_local);
}

void EscenaMundo::establecer_mapa(const MapaDatosDTO& nuevo, GestorAudio& audio) {
    mapa_actual = nuevo.nombre;
    renderizador_mapa.establecer_mapa(nuevo);
    audio.tocar_musica_de_mapa(nuevo.nombre);
}

void EscenaMundo::cambiar_mapa(const CambioMapaMensaje& cambio, GestorAudio& audio) {
    establecer_mapa(cambio.mapa, audio);
    enemigos.limpiar();
    tipos_enemigos.clear();
    animales.sincronizar({});
    objetos.limpiar();
    items.limpiar();
    llamas.limpiar();
}

void EscenaMundo::sincronizar_snapshot(const JuegoSnapshot& snapshot) {
    const auto local = std::find_if(
        snapshot.jugadores.begin(), snapshot.jugadores.end(),
        [this](const JugadorDTO& j) { return j.id == id_jugador_local; });
    if (local != snapshot.jugadores.end() && !mapa_actual.empty() &&
        local->mapa != mapa_actual) {
        return;
    }

    jugadores.clear();
    for (const JugadorDTO& dto : snapshot.jugadores) {
        if (dto.mapa == mapa_actual) {
            jugadores.push_back(dto);
        }
    }
    jugadores_visuales.sincronizar(jugadores);

    for (const EnemigoDTO& enemigo : snapshot.enemigos) {
        tipos_enemigos[enemigo.id] = enemigo.tipo;
    }
    enemigos.sincronizar(snapshot.enemigos);
    llamas.sincronizar(snapshot.proyectiles);
    animales.sincronizar(snapshot.animales);
}

std::optional<TipoEnemigo> EscenaMundo::tipo_de_enemigo(std::uint32_t id) const {
    const auto it = tipos_enemigos.find(id);
    if (it == tipos_enemigos.end()) {
        return std::nullopt;
    }
    return it->second;
}

void EscenaMundo::registrar_accion(const AccionRealizadaMensaje& accion, GestorAudio& audio) {
    enemigos.reaccionar(accion.id, accion.accion);
    jugadores_visuales.reaccionar(accion.id, accion.accion, accion.direccion);
    audio.reproducir_accion(accion.accion, tipo_de_enemigo(accion.id));
}

void EscenaMundo::agregar_objeto(const ObjetoAgregadoMensaje& mensaje) {
    items.agregar(mensaje);
    objetos.agregar(mensaje);
}

void EscenaMundo::actualizar_objeto(const ObjetoActualizadoMensaje& mensaje, GestorAudio& audio) {
    if (objetos.abre_un_cofre(mensaje)) {
        audio.reproducir(EfectoSonido::ABRIR_COFRE);
    }
    objetos.actualizar(mensaje);
}

void EscenaMundo::eliminar_objeto(std::uint32_t id) {
    items.eliminar(id);
    objetos.eliminar(id);
}

bool EscenaMundo::jugador_local_se_mueve() const {
    const auto it = std::find_if(jugadores.begin(), jugadores.end(),
        [this](const JugadorDTO& jugador) {
            return jugador.id == id_jugador_local;
        });
    return it != jugadores.end() && it->esta_moviendose && !it->esta_inconsciente;
}

void EscenaMundo::actualizar_pasos(GestorAudio& audio) {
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

void EscenaMundo::actualizar_animales(const std::vector<AnimalDTO>& nuevos) {
    animales.sincronizar(nuevos);
}

void EscenaMundo::avanzar(float segundos, GestorAudio& audio) {
    enemigos.avanzar(segundos);
    animales.avanzar(segundos);
    jugadores_visuales.avanzar(segundos);
    actualizar_pasos(audio);
    items.avanzar(segundos);
    objetos.avanzar(segundos);
    renderizador_mapa.avanzar(segundos);
}

void EscenaMundo::dibujar() {
    const SDL2pp::Point offset = get_camara();

    renderizador_mapa.dibujar_suelo(offset);
    renderizador_mapa.dibujar_decoracion(offset);

    objetos.dibujar(offset);
    items.dibujar(offset);
    sangre.dibujar(jugadores, offset);
    jugadores_visuales.dibujar(offset);
    enemigos.dibujar(offset);
    animales.dibujar(offset);
    llamas.dibujar(offset);

    renderizador_mapa.dibujar_techo(offset);
}
