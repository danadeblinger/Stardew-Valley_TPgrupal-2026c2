#ifndef MUNDO_MAPA_H
#define MUNDO_MAPA_H

#include <cstdint>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
#include <optional>

#include "common/common_constantes.h"
#include "common/common_dtos.h"

#include "avance_pelea.h"
#include "proyectil.h"
//#include "common/common_estado_objeto.h"
#include "nivel_generado.h"
#include "server/juego_modelo/RNG.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/juego_modelo/enemigos/enemigo.h"
#include "server/juego_modelo/enemigos/orco.h"
#include "server/juego_modelo/interactuables/mineral.h"
#include "server/juego_modelo/interactuables/interactuable.h"
#include "server/juego_modelo/interactuables/trampa.h"
#include "server/juego_modelo/jugador.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/registro_objetos.h"

#include "mapa.h"
/*
struct StatsEnemigo {
    uint16_t vida_maxima;
    float velocidad;
    uint16_t danio_ataque;
    ...
};

struct ConfigEnemigos {
    StatsEnemigo esqueleto;
    StatsEnemigo orco;
    ...
};
*/

struct ItemSuelo {
    uint32_t id;
    TipoObjeto tipo;
    uint8_t cantidad;
    Hitbox hitbox;
};

struct ItemDecoracion {
    uint32_t id;
    TipoObjeto tipo;
    Hitbox hitbox;
};

struct CambioPortalPendiente {
    uint32_t id_jugador;
    std::string mapa_origen;
    std::string mapa_destino;
    Posicion llegada;
};
struct DatosCultivo {
    TipoObjeto fruto;
    uint8_t dias_crecimiento;
    uint8_t riegos_requeridos;
    bool tolera_riego;
    bool recosechable;
    uint8_t dias_recosecha;
};

class MundoMapa {
private:
    using Jugadores = std::unordered_map<uint32_t, Jugador>;
    Mapa mapa;
    const ConfiguracionJuego& config;
    const RegistroObjetos& registro;
    uint32_t id_item;
    uint32_t id_npc;
    uint32_t id_cultivo;
    uint32_t id_cofre;
    uint32_t id_enemigo;
    uint32_t id_proyectil;
    uint32_t id_trampa;
    std::string nombre;
    uint32_t id_animal;
    uint32_t id_mineral;
    uint32_t id_mueble_set;
    uint32_t id_decoracion;
    uint32_t id_cama;
    uint32_t nivel_actual;
    bool habia_jugadores;
    bool subir_nivel_pendiente;
    RNG rng;
    std::unordered_map<uint32_t, Proyectil> proyectiles;
    std::unordered_map<uint32_t, std::unique_ptr<Enemigo>> enemigos;
    std::unordered_map<uint32_t, ItemSuelo> items_en_suelo;
    std::unordered_map<uint32_t, std::unique_ptr<Interactuable>> interactuables;
    std::unordered_map<uint32_t, ItemDecoracion> decoraciones;
    std::vector<CambioPortalPendiente> cambios_mapa_pendientes;
    std::vector<AvancePelea> avances_pelea_pendientes;
    std::map<uint32_t, uint32_t> orcos_caidos_por_grupo;
    std::map<uint32_t, std::set<uint32_t>> vampiros_caidos_por_pareja;
    uint32_t racha_esqueletos;
    uint32_t ultima_sala_esqueleto;
    uint32_t id_grupo_manada;
    bool sala_con_calavera;
    bool danio_recibido_en_sala;
    
    std::optional<Posicion> buscar_posicion_animal(TipoObjeto especie) const;
    bool esta_en_sector_animal(const Hitbox& hitbox, TipoObjeto especie) const;

    void actualizar_jugadores(float delta_time, Jugadores& jugadores);
    void actualizar_interactuables(float delta_time, ResultadoAccionCliente& resultado);
    void actualizar_enemigos(float delta_time, Jugadores& jugadores,
                             ResultadoAccionCliente& resultado);
    void actualizar_proyectiles(float delta_time, Jugadores& jugadores,
                                ResultadoAccionCliente& resultado);
    void eliminar_enemigos_muertos();
    void limpiar_eliminados(ResultadoAccionCliente& resultado);
    void procesar_recoleccion_items(Jugadores& jugadores, ResultadoAccionCliente& resultado);

    void crear_enemigo(const SpawnEnemigo& spawn);
    void mover_enemigo(Enemigo& enemigo, const Posicion& futura, const Jugadores& jugadores);

    void aplicar_danio_de_objetos(Jugadores& jugadores, ResultadoAccionCliente& resultado);
    
    void golpear_jugadores_con(Interactuable& objeto, Jugadores& jugadores,
        ResultadoAccionCliente& resultado);

    void crear_trampa(const SpawnTrampa& spawn);

    void crear_cofre_mazmorra(const SpawnCofre& spawn);

    void crear_npc(const SpawnNpc& spawn);

    void crear_cama(const SpawnCama& spawn);

    uint8_t contar_animales(TipoObjeto especie) const;

    Jugador* elegir_objetivo(const Enemigo& enemigo, Jugadores& jugadores) const;
    void atacar_jugador(Enemigo& enemigo, Jugador& objetivo, ResultadoAccionCliente& resultado);
    void notificar_sangre_en_zona(const Hitbox& pos_sangre, Enemigo& vampiro);

    bool colisiona_con_interactuables(const Hitbox& hitbox, uint32_t id_ignorado = 0) const;
    bool colisiona_con_enemigos(const Hitbox& hitbox, const Enemigo* enemigo_comparar) const;
    bool colisiona_con_jugadores(const Hitbox& hitbox, const Jugador* jugador_a_comparar,
                                 const Jugadores& jugadores) const;
    bool jugador_puede_ocupar(const Hitbox& hitbox, const Jugador& jugador,
                              const Jugadores& jugadores) const;
    bool enemigo_puede_ocupar(const Hitbox& hitbox, const Enemigo& enemigo,
                              const Jugadores& jugadores) const;

    void disparar(const Enemigo& origen, const Jugador& objetivo, float velocidad, uint16_t danio,
                  TipoLlama tipo);

    void enviar_accion(uint32_t id_personaje, AccionAnimada accion, Direccion direccion,
                       ResultadoAccionCliente& resultado);

    Interactuable* interactuable_en(const Hitbox& zona);

    void agregar_enemigo(std::unique_ptr<Enemigo> enemigo);
    void crear_pareja_vampiros(const SpawnEnemigo& spawn);
    void avisar_muerte_a_pareja(const Enemigo& caido);
    bool crear_cultivo(Jugador& jugador, uint8_t casillero, const Hitbox& zona, const DatosCultivo& datos, ResultadoAccionCliente& resultado);

    std::unique_ptr<Interactuable> armar_npc(uint32_t id, TipoObjeto tipo,
        const Hitbox& hitbox) const;
    
    std::vector<TipoObjeto> ids_de(CategoriaObjeto categoria) const;

    std::optional<DatosCultivo> datos_cultivo(TipoObjeto semilla) const;

    void crear_mineral(const SpawnMineral& spawn);
    void entregar_mineral(const Interactuable& roca, const Jugador& jugador, ResultadoAccionCliente& resultado);

    void invocar_manada_orcos(const Hitbox& cerca_de, ResultadoAccionCliente& resultado);
    bool intentar_agregar_orco(const Posicion& posicion, uint32_t id_grupo);

    EstadoObjeto estado_de_item(TipoObjeto tipo) const;

    void instanciar(const NivelGenerado& nivel);
    
    void cargar_nivel();
    void vaciar_nivel();
    void reiniciar_caverna();
    void subir_nivel(Jugadores& jugadores, ResultadoAccionCliente& resultado);
    void resolver_nivel_caverna(Jugadores& jugadores, ResultadoAccionCliente& resultado);
    void registrar_portal(const Portal& portal, const Jugador& jugador);
    
    bool hay_jugadores_en_mapa(const Jugadores& jugadores) const;
    
    void notificar_sangre(const Jugadores& jugadores);

    void crear_mueble_set(const SpawnSetComunitario& spawn);

    void registrar_baja_para_set(const Enemigo& enemigo);
    void registrar_esqueleto_caido();
    void registrar_vampiro_caido(const Enemigo& vampiro);
    void registrar_orco_caido(const Enemigo& orco);
    void registrar_sala_sin_danio();
    void reiniciar_seguimiento_pelea();
    bool hay_enemigo_de_tipo(TipoEnemigo tipo) const;
    bool es_cuadro(TipoObjeto tipo) const;
    bool ubicacion_valida(TipoObjeto tipo, uint16_t tile_x, uint16_t tile_y, const Hitbox& zona);
    bool hay_objetos_en_lugar(const Hitbox& zona);

    Hitbox zona_de_tile(uint16_t x_tile, uint16_t y_tile) const;

public:
    MundoMapa(const Mapa& mapa, const std::string& nombre_mundo_mapa, const ConfiguracionJuego& config, const RegistroObjetos& registro);

    void actualizar(float delta_time, Jugadores& jugadores, ResultadoAccionCliente& resultado);

    bool atacar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool regar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool picar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool cavar_en(const Hitbox& hitbox, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x, uint16_t tile_y, ResultadoAccionCliente& resultado);
    bool colocar_decoracion(Jugador& jugador, uint8_t casillero, TipoObjeto tipo, uint16_t tile_x, uint16_t tile_y, ResultadoAccionCliente& resultado);

    void interactuar_con(Jugador& jugador, uint16_t x_tile, uint16_t y_tile,
                         ResultadoAccionCliente& resultado);

    Interactuable* get_interactuable_por_id(uint32_t id);
    Interactuable* interactuable_en_tile(uint16_t x_tile, uint16_t y_tile);

    bool animal_puede_ocupar(const Hitbox& hitbox, uint32_t id_animal) const;
    bool puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const;
    bool agregar_animal(TipoObjeto especie, uint8_t cantidad);
    bool vender_animales(TipoObjeto especie, uint8_t cantidad, ResultadoAccionCliente& resultado);

    void procesar_fin_de_dia(ResultadoAccionCliente& resultado);
    bool pasar_de_nivel();
    void cuidar_todos(TipoInteractuable tipo, Jugador& jugador, ResultadoAccionCliente& resultado);

    const std::string& get_nombre() const;

    // Le manda al jugador el mapa y los objetos que hay
    void presentar_a(uint32_t id_jugador, const Posicion& llegada, ResultadoAccionCliente& resultado) const;

    void soltar_item(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos,
                     ResultadoAccionCliente& resultado);

    std::vector<CambioPortalPendiente> get_cambios_mapa();
    std::vector<EnemigoDTO> get_enemigos_dto() const;
    std::vector<ProyectilDTO> get_proyectiles_dto() const;
    std::vector<AnimalDTO> get_animales_dto() const;
    std::vector<ObjetoAgregadoMensaje> get_objetos_agregados() const;
    std::vector<AvancePelea> get_avances_pelea();

    const Mapa& get_mapa() const;

    MundoMapa(const MundoMapa&) = delete;
    MundoMapa& operator=(const MundoMapa&) = delete;
};

#endif
