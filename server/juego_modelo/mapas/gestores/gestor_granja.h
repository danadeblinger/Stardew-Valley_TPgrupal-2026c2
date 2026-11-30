#ifndef GESTOR_GRANJA_H
#define GESTOR_GRANJA_H

#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/juego_modelo/mapas/objetos/animales.h"
#include "server/juego_modelo/mapas/objetos/cultivos.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/persistencia/datos_persistencia.h"

class Jugador;
class MundoMapa;

class GestorGranja {
private:
    MundoMapa& mundo;
    ObjetosMundo& objetos;
    const ConfiguracionJuego& config;
    Cultivos cultivos;
    Animales animales;

    Hitbox hitbox_de_animal(TipoObjeto especie, const Posicion& pos) const;
    bool crear_cultivo(Jugador& jugador, uint8_t casillero, const Hitbox& zona,
                       const ConfigCultivo& datos, ResultadoAccionCliente& resultado);
    std::optional<Posicion> buscar_posicion_animal(TipoObjeto especie) const;


public:
     GestorGranja(MundoMapa& mundo, ObjetosMundo& objetos, const ConfiguracionJuego& config);

    bool cavar_en(const Hitbox& zona, const Jugador& jugador, ResultadoAccionCliente& resultado);
    bool plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x,
                    uint16_t tile_y, ResultadoAccionCliente& resultado);
    bool regar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);

    bool puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const;
    bool agregar_animal(TipoObjeto especie, uint8_t cantidad);
    bool vender_animales(TipoObjeto especie, uint8_t cantidad, ResultadoAccionCliente& resultado);

    void cargar_cultivo(const DataCultivo& data);
    void cargar_animal(const DataAnimal& data);

    void actualizar(float dt, std::unordered_map<uint32_t, Jugador>& jugadores,
                    ResultadoAccionCliente& resultado);
    void al_terminar_dia();
    void cuidar_cultivos(Jugador& jugador, ResultadoAccionCliente& resultado);
    void cuidar_animales(Jugador& jugador, ResultadoAccionCliente& resultado);

    std::vector<AnimalDTO> get_animales_dto() const;
    std::vector<DataCultivo> obtener_datos_cultivos() const;
    std::vector<DataAnimal> obtener_datos_animales() const;
};

#endif
