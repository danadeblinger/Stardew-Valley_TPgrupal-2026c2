#include "calavera.h"

Calavera::Calavera(uint32_t id, Posicion pos, TipoLlama tipo_llama, const ConfigCalavera& config):
        Enemigo(id, TipoEnemigo::CALAVERA, config.vida, DANIO_CONTACTO_CALAVERA, pos,
                ANCHO_HITBOX_CALAVERA, ALTO_HITBOX_CALAVERA, VELOCIDAD_CALAVERA,
                config.rango_vision, RANGO_ACCION_CALAVERA, config.cooldown),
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

std::optional<DisparoLlama> Calavera::debe_disparar() {
    if (!tiene_objetivo || temporizador_disparo > 0) {
        return std::nullopt;
    }

    temporizador_disparo = cooldown_accion;
    const bool azul = (tipo_llama == TipoLlama::AZUL);
    DisparoLlama disparo;

    disparo.danio = azul ? danio_llama :
                           static_cast<uint16_t>(danio_llama * MULTIPLICADOR_DANIO_LLAMA_VERDE);

    disparo.velocidad = azul ? velocidad_llama : velocidad_llama / DIVISOR_VELOCIDAD_LLAMA_VERDE;

    disparo.tipo = tipo_llama;
    return disparo;
}

bool Calavera::esta_esperando_revivir() const { return false; }
bool Calavera::debe_ser_eliminado() { return false; }
bool Calavera::debe_entregar_recompensa() { return false; }
void Calavera::notificar_muerte_aliado() { return; }
bool Calavera::debe_droppear_oro() { return false; }
bool Calavera::debe_droppear_plata() { return false; }
bool Calavera::es_atacable() const { return false; }
