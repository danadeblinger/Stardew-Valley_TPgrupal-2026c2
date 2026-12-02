#ifndef ANIMALES_H
#define ANIMALES_H

#include <cstdint>
#include <unordered_map>
#include <vector>

#include "server/juego_modelo/interactuables/animal.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/persistencia/datos_persistencia.h"

class ColisionesMapa;
class GestorItemsSuelo;

class Animales: public Clickeable {
private:
    ObjetosMundo& objetos;
    const ColisionesMapa& colisiones;
    GestorItemsSuelo& items_suelo;
    const ConfiguracionJuego& config;
    uint32_t siguiente_id;
    std::unordered_map<uint32_t, Animal> animales;

public:
    Animales(ObjetosMundo& objetos, const ColisionesMapa& colisiones, GestorItemsSuelo& items_suelo,
             const ConfiguracionJuego& config);

    uint32_t agregar(TipoObjeto especie, const Hitbox& hitbox);
    void quitar(uint32_t id);
    void cargar(const DataAnimal& data);
    uint8_t contar(TipoObjeto especie) const;
    std::vector<uint32_t> ids_de_especie(TipoObjeto especie, uint8_t max_cantidad) const;

    void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                    ResultadoAccionCliente& resultado);
    void al_terminar_dia();
    void cuidar_todos(Jugador& jugador, ResultadoAccionCliente& resultado);

    std::vector<AnimalDTO> get_dtos() const;
    std::vector<DataAnimal> obtener_datos() const;
};

#endif
