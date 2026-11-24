#ifndef GESTOR_COMBATE_H
#define GESTOR_COMBATE_H

#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>
#include <set>
#include <map>

#include "common/common_dtos.h"
#include "server/juego_modelo/RNG.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/juego_modelo/enemigos/enemigo.h"
#include "server/juego_modelo/mapas/avance_pelea.h"
#include "server/juego_modelo/mapas/proyectil.h"
#include "server/juego_modelo/mapas/spawns.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "common/common_constantes.h"

class Jugador;
class MundoMapa;

class GestorCombate {
    using Jugadores = std::unordered_map<uint32_t, Jugador>;
private:
    MundoMapa& mundo;
    const ConfiguracionJuego& config;
    RNG& rng;

    uint32_t id_enemigo;
    uint32_t id_proyectil;
    uint32_t racha_esqueletos;
    uint32_t ultima_sala_esqueleto;
    uint32_t id_grupo_manada;
    bool sala_con_calavera;
    bool danio_recibido_en_sala;

    std::unordered_map<uint32_t, std::unique_ptr<Enemigo>> enemigos;
    std::unordered_map<uint32_t, Proyectil> proyectiles;

    std::vector<AvancePelea> avances_pelea_pendientes;
    std::map<uint32_t, uint32_t> orcos_caidos_por_grupo;
    std::map<uint32_t, std::set<uint32_t>> vampiros_caidos_por_pareja;

    void actualizar_enemigos(float delta_time, Jugadores& jugadores,  ResultadoAccionCliente& resultado);
    void actualizar_proyectiles(float delta_time, Jugadores& jugadores, ResultadoAccionCliente& resultado);
    void eliminar_enemigos_muertos();

    void mover_enemigo(Enemigo& enemigo, const Posicion& futura, const Jugadores& jugadores);
    Jugador* elegir_objetivo(const Enemigo& enemigo, Jugadores& jugadores) const;
    void atacar_jugador(Enemigo& enemigo, Jugador& objetivo, ResultadoAccionCliente& resultado);
    void disparar(const Enemigo& origen, const Jugador& objetivo, float velocidad, uint16_t danio, TipoLlama tipo);

    void agregar_enemigo(std::unique_ptr<Enemigo> enemigo);
    void crear_pareja_vampiros(const SpawnEnemigo& spawn);
    void avisar_muerte_a_pareja(const Enemigo& caido);
    bool intentar_agregar_orco(const Posicion& posicion, uint32_t id_grupo);

    void notificar_sangre(const Jugadores& jugadores);
    void notificar_sangre_en_zona(const Hitbox& pos_sangre, Enemigo& vampiro);
    void enviar_accion(uint32_t id_personaje, AccionAnimada accion, Direccion direccion, ResultadoAccionCliente& resultado) const;

    void registrar_baja_para_set(const Enemigo& enemigo);
    void registrar_esqueleto_caido();
    void registrar_vampiro_caido(const Enemigo& vampiro);
    void registrar_orco_caido(const Enemigo& orco);
    void registrar_sala_sin_danio();
    void reiniciar_seguimiento_pelea();
    bool hay_enemigo_de_tipo(TipoEnemigo tipo) const;

public:
    GestorCombate(MundoMapa& mundo, const ConfiguracionJuego& config, RNG& rng);

    void actualizar(float delta_time, Jugadores& jugadores, ResultadoAccionCliente& resultado);

    void crear_enemigo(const SpawnEnemigo& spawn);
    void invocar_manada_orcos(const Hitbox& cerca_de, ResultadoAccionCliente& resultado);

    bool atacar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);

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