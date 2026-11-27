#include "trampa.h"

#include "server/juego_modelo/jugador.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

Trampa::Trampa(uint32_t id, TipoObjeto tipo, const Hitbox& hitbox, const ConfigTrampa& config, Direccion orientacion):
        Interactuable(id, TipoInteractuable::TRAMPA, tipo, false, hitbox),
        danio(config.danio),
        segundos_inactiva(config.segundos_inactiva),
        segundos_activa(config.segundos_activa),
        temporizador(0),
        activa(false),
        orientacion(orientacion) {}

Direccion Trampa::get_orientacion() const { return orientacion; }

void Trampa::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::SISTEMA, "Mazmorra", "Es una trampa, cuidado."});
}

// Al cambiar el estado se conserva lo que sobra del temporizador para que el ciclo no se vaya
// desfasando
void Trampa::actualizar(float delta_time, MundoMapa& mundo, const std::unordered_map<uint32_t, Jugador>& /*jugadores*/,ResultadoAccionCliente& resultado) {
    temporizador += delta_time;
    const float duracion = activa ? segundos_activa : segundos_inactiva;
    if (temporizador < duracion) {
        return;
    }
    temporizador -= duracion;
    activa = !activa;
    golpeados.clear();
    resultado.a_mapa(mundo.get_nombre(), ObjetoActualizadoMensaje{id, get_estado()});
}

EstadoObjeto Trampa::get_estado() const {
    return activa ? EstadoObjeto::ETAPA_1 : EstadoObjeto::ETAPA_0;
}


bool Trampa::registrar_golpe(uint32_t id_jugador) { 
    return golpeados.insert(id_jugador).second; 
}

uint16_t Trampa::danio_actual() const { 
    return static_cast<uint16_t>(activa ? danio : 0); 
}
