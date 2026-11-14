#include "trampa.h"

#include "server/juego_modelo/jugador.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

Trampa::Trampa(uint32_t id, TipoObjeto tipo, const Hitbox& hitbox, const ConfigTrampa& config):
    Interactuable(id, TipoInteractuable::TRAMPA, tipo, false, hitbox),
    danio(config.danio),
    segundos_inactiva(config.segundos_inactiva),
    segundos_activa(config.segundos_activa),
    temporizador(0),
    activa(false) {}

void Trampa::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::SISTEMA, "Mazmorra", "Es una trampa, cuidado."});
}

// Al cambiar el estado se conserva lo que sobra del temporizador para que el ciclo no se vaya desfasando
void Trampa::actualizar(float delta_time, MundoMapa& mundo, ResultadoAccionCliente& resultado) {
    temporizador += delta_time;
    const float duracion = activa ? segundos_activa : segundos_inactiva;
    if (temporizador < duracion) {
        return;
    }
    temporizador -= duracion;
    activa = !activa;
    golpeados.clear();
    resultado.a_mapa(mundo.obtener_nombre(), ObjetoActualizadoMensaje{id, get_estado()});
}

void Trampa::al_terminar_dia(ResultadoAccionCliente&) {}

bool Trampa::debe_ser_eliminado() const { return false; }

EstadoObjeto Trampa::get_estado() const {
    return activa ? EstadoObjeto::ETAPA_1 : EstadoObjeto::ETAPA_0;
}

bool Trampa::esta_activa() const { return activa; }

uint16_t Trampa::get_danio() const { return danio; }

bool Trampa::registrar_golpe(uint32_t id_jugador) { 
    return golpeados.insert(id_jugador).second; 
}
