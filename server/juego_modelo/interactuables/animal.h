#ifndef ANIMAL_H
#define ANIMAL_H

#include "common/common_direccion.h"
#include "server/juego_modelo/RNG.h"
#include "server/persistencia/datos_persistencia.h"


#include "interactuable.h"
class Animal: public Interactuable {
private:
    Direccion direccion;
    bool esta_moviendo;
    float velocidad;
    float tiempo_hasta_cambiar;  // para que camine durante un tiempo y luego pare

    TipoObjeto producto;  // Leche o huevo
    uint8_t dias_para_producir;
    uint8_t dias_sin_producir;
    bool producto_listo;
    bool aviso_pendiente;  // para avisar una sola vez que la vaca está lista

    RNG rng;
    void caminar(float delta_time, MundoMapa& mundo, const std::unordered_map<uint32_t, Jugador>& jugadores);
    void manejar_producto_listo(MundoMapa& mundo, ResultadoAccionCliente& resultado);

public:
    Animal(uint32_t id, TipoObjeto especie, const Hitbox& hitbox);

    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void actualizar(float delta_time, MundoMapa& mundo, const std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado) override;
    void al_terminar_dia(ResultadoAccionCliente& resultado) override;
    void cuidar(Jugador& jugador, ResultadoAccionCliente& resultado) override;

    std::optional<AnimalDTO> get_animal_dto() const override;

    void cargar_data(const DataAnimal& data);
    DataAnimal obtener_data() const;
};

#endif
