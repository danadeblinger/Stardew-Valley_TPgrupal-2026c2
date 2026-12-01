#ifndef GESTOR_COMBATE_H
#define GESTOR_COMBATE_H

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/enemigos/enemigo.h"
#include "server/juego_modelo/mapas/caverna/avance_pelea.h"
#include "server/juego_modelo/mapas/caverna/proyectil.h"
#include "server/juego_modelo/mapas/caverna/seguimiento_pelea.h"
#include "server/juego_modelo/mapas/estructura/mapa.h"
#include "server/juego_modelo/mapas/estructura/spawns.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/RNG.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"

class Jugador;
class ColisionesMapa;
class GestorItemsSuelo;

class GestorCombate {
private:
   
    const Mapa& mapa;
    const std::string& nombre_mapa;
    const ColisionesMapa& colisiones;
    GestorItemsSuelo& items_suelo;
    const ConfiguracionJuego& config;
    RNG& rng;

    uint32_t id_enemigo;
    uint32_t id_proyectil;
    uint32_t id_grupo_manada;

    std::unordered_map<uint32_t, std::unique_ptr<Enemigo>> enemigos;
    std::unordered_map<uint32_t, Proyectil> proyectiles;
    SeguimientoPelea seguimiento;

    void actualizar_enemigos(float delta_time, uint32_t nivel_actual,
                             std::unordered_map<uint32_t, Jugador>& jugadores,
                             ResultadoAccionCliente& resultado);
    void actualizar_proyectiles(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                                ResultadoAccionCliente& resultado);
    void eliminar_enemigos_muertos();

    bool enemigo_puede_ocupar(const Hitbox& hitbox, const Enemigo& enemigo,
                              const std::unordered_map<uint32_t, Jugador>& jugadores) const;
    void mover_enemigo(Enemigo& enemigo, const Posicion& futura,
                       const std::unordered_map<uint32_t, Jugador>& jugadores);
    Jugador* elegir_objetivo(const Enemigo& enemigo,
                             std::unordered_map<uint32_t, Jugador>& jugadores) const;
    void atacar_jugador(Enemigo& enemigo, Jugador& objetivo, ResultadoAccionCliente& resultado);
    void disparar(const Enemigo& origen, const Jugador& objetivo, float velocidad, uint16_t danio,
                  TipoLlama tipo);

    void agregar_enemigo(std::unique_ptr<Enemigo> enemigo);
    void crear_pareja_vampiros(const SpawnEnemigo& spawn);
    void avisar_muerte_a_pareja(const Enemigo& caido);
    bool intentar_agregar_orco(const Posicion& posicion, uint32_t id_grupo);

    void notificar_sangre(const std::unordered_map<uint32_t, Jugador>& jugadores);
    void notificar_sangre_en_zona(const Hitbox& pos_sangre, Enemigo& vampiro);
    bool hay_enemigo_de_tipo(TipoEnemigo tipo) const;

public:
    GestorCombate(const Mapa& mapa, const std::string& nombre_mapa,
                  const ColisionesMapa& colisiones, GestorItemsSuelo& items_suelo,
                  const ConfiguracionJuego& config, RNG& rng);

    void actualizar(float delta_time, uint32_t nivel_actual,
                    std::unordered_map<uint32_t, Jugador>& jugadores,
                    ResultadoAccionCliente& resultado);

    void crear_enemigo(const SpawnEnemigo& spawn);
    void invocar_manada_orcos(const Hitbox& cerca_de, ResultadoAccionCliente& resultado);

    bool atacar_en(const Hitbox& zona, const Jugador& jugador, ResultadoAccionCliente& resultado);
    bool colisiona_con_enemigos(const Hitbox& hitbox, const Enemigo* enemigo_a_comparar) const;

    void limpiar();
    void cargar_nivel();
    void reiniciar_caverna();
    void subir_nivel();

    std::vector<AvancePelea> get_avances_pelea();
    std::vector<EnemigoDTO> get_enemigos_dto() const;
    std::vector<ProyectilDTO> get_proyectiles_dto() const;
};

#endif