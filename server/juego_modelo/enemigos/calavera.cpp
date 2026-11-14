#include "calavera.h"

Calavera::Calavera(uint32_t id, Posicion pos, TipoLlama tipo_llama,
    const ConfigCalavera& config):
    Enemigo(id, TipoEnemigo::CALAVERA, config.vida, 0,
        pos, 14, 14, 0, config.rango_vision, 2, config.cooldown),
    temporizador_disparo(0),
    tipo_llama(tipo_llama),
    danio_llama(config.danio_llama),
    velocidad_llama(config.velocidad_llama) {}

void Calavera::recibir_danio(uint16_t /*cantidad*/) { return; }

void Calavera::actualizar(float delta_time) {
    if (temporizador_disparo > 0) {
        temporizador_disparo -= delta_time;
    }
}

bool Calavera::atacar(Personaje& /* objetivo*/) { return false; }

bool Calavera::debe_disparar(float& velocidad, uint16_t& danio, TipoLlama& llama) {
    if (!tiene_objetivo || temporizador_disparo > 0) {
        return false;
    }
    temporizador_disparo = cooldown_accion;
    const bool azul = (tipo_llama == TipoLlama::AZUL);

    danio = azul ? danio_llama :
        static_cast<uint16_t>(danio_llama * MULTIPLICADOR_DANIO_LLAMA_VERDE);

    velocidad = azul ? velocidad_llama :
        velocidad_llama / DIVISOR_VELOCIDAD_LLAMA_VERDE;
    
    llama = tipo_llama;
    return true;
}

bool Calavera::esta_esperando_revivir() const { return false; }
bool Calavera::debe_ser_eliminado() { return false; }
bool Calavera::debe_entregar_recompensa() { return false; }
void Calavera::notificar_muerte_aliado() { return; }
bool Calavera::debe_droppear_oro() { return false; }
bool Calavera::debe_droppear_plata() { return false; }
bool Calavera::es_atacable() const { return false; }
