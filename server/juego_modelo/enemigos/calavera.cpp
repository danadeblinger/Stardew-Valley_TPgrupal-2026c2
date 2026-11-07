#include "calavera.h"

Calavera::Calavera(uint32_t id, Posicion pos, TipoLlama tipo_llama):
        Enemigo(id, TipoEnemigo::CALAVERA, 100000, 0, pos, 14, 14, 0, 215, 2, 2),
        temporizador_disparo(0),
        tipo_llama(tipo_llama) {}

void Calavera::recibir_danio(uint16_t cantidad) { return; }

void Calavera::actualizar(float delta_time) {
    if (!tiene_objetivo)
        return;

    if (temporizador_disparo > 0) {
        temporizador_disparo -= delta_time;
    }
}

bool Calavera::debe_disparar(float& velocidad_llama, uint16_t& danio_llama) {
    if (tiene_objetivo && temporizador_disparo <= 0) {
        temporizador_disparo = cooldown_accion;

        if (tipo_llama == TipoLlama::AZUL) {
            danio_llama = 10;
            velocidad_llama = 100;
        } else {  // VERDE
            danio_llama = 20;
            velocidad_llama = 50;
        }
        return true;
    }
    return false;
}

bool Calavera::esta_esperando_revivir() const { return false; }
bool Calavera::debe_ser_eliminado() { return false; }
bool Calavera::debe_entregar_recompensa() { return false; }
void Calavera::notificar_muerte_aliado() { return; }
bool Calavera::debe_droppear_oro() { return false; }
bool Calavera::debe_droppear_plata() { return false; }
