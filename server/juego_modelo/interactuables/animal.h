#ifndef ANIMAL_H
#define ANIMAL_H

#include <cstdint>
#include <unordered_map>

#include "common/common_constantes.h"
#include "common/common_direccion.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/RNG.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/persistencia/datos_persistencia.h"

class ColisionesMapa;
class GestorItemsSuelo;

class Animal {
private:
    TipoObjeto especie;
    Direccion direccion;
    bool esta_moviendo;
    float velocidad;
    float tiempo_hasta_cambiar;

    TipoObjeto producto;
    uint8_t dias_para_producir;
    uint8_t dias_sin_producir;
    bool producto_listo;
    bool aviso_pendiente;

    RNG rng;
    uint32_t id_en_mapa = 0;  // lo guarda actualizar() para poder avisar al cliente

    void caminar(uint32_t id, Hitbox& hitbox, float dt, const ColisionesMapa& colisiones,
                 const std::unordered_map<uint32_t, Jugador>& jugadores);
    void manejar_producto_listo(uint32_t id, const Hitbox& hitbox, GestorItemsSuelo& items_suelo,
                                ResultadoAccionCliente& resultado);

public:
    Animal(TipoObjeto especie, const ConfigAnimal& cfg);

    TipoObjeto get_especie() const;
    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado);
    void actualizar(uint32_t id, Hitbox& hitbox, float delta_time, const ColisionesMapa& colisiones,
                    GestorItemsSuelo& items_suelo,
                    const std::unordered_map<uint32_t, Jugador>& jugadores,
                    ResultadoAccionCliente& resultado);
    void al_terminar_dia();
    void cuidar(Jugador& jugador, ResultadoAccionCliente& resultado);

    AnimalDTO get_dto(uint32_t id, const Hitbox& hitbox) const;
    void cargar_data(const DataAnimal& data);
    DataAnimal obtener_data(const Hitbox& hitbox) const;
};

#endif
