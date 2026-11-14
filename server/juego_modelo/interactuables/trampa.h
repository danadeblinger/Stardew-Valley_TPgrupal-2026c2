#ifndef TRAMPA_H
#define TRAMPA_H

#include <cstdint>
#include <unordered_set>

#include "server/juego_modelo/configuracion_juego.h"
#include "interactuable.h"

// Se activa y desactiva por tiempo
class Trampa: public Interactuable {
private:
    const uint16_t danio;
    const float segundos_inactiva;
    const float segundos_activa;
    float temporizador;
    bool activa;
    std::unordered_set<uint32_t> golpeados; 

public:
    Trampa(uint32_t id, TipoObjeto tipo, const Hitbox& hitbox, const ConfigTrampa& config);
    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void actualizar(float delta_time, MundoMapa& mundo,
        ResultadoAccionCliente& resultado) override;
    void al_terminar_dia(ResultadoAccionCliente& resultado) override;
    bool debe_ser_eliminado() const override;
    EstadoObjeto get_estado() const override;
    bool esta_activa() const;
    uint16_t get_danio() const;
    
    // true si es la primera vez que esta activacion golpea a ese jugador
    bool registrar_golpe(uint32_t id_jugador);
};

#endif
