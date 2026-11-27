#ifndef MUNDO_MAPA_H
#define MUNDO_MAPA_H

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "avance_pelea.h"
#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "creacion_interactuables.h"
#include "gestores/gestor_combate.h"
#include "gestores/gestor_granja.h"
#include "mapa.h"
#include "nivel_generado.h"
#include "persistencia_mundo_mapa.h"
#include "server/juego_modelo/RNG.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/juego_modelo/interactuables/interactuable.h"
#include "server/juego_modelo/jugador.h"
#include "server/juego_modelo/registro_objetos.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/persistencia/datos_persistencia.h"
struct ItemSuelo {
    uint32_t id;
    TipoObjeto tipo;
    uint8_t cantidad;
    Hitbox hitbox;
};

struct ItemDecoracion {
    uint32_t id;
    TipoObjeto tipo;
    Posicion posicion;
    Hitbox hitbox;
};

struct CambioPortalPendiente {
    uint32_t id_jugador;
    std::string mapa_origen;
    std::string mapa_destino;
    Posicion llegada;
};


class MundoMapa {
     using Jugadores = std::unordered_map<uint32_t, Jugador>;
private:
   
    Mapa mapa;
    const ConfiguracionJuego& config;
    const RegistroObjetos& registro;
    std::string nombre;
    RNG rng;

    uint32_t id_item;
    uint32_t id_decoracion;

    uint32_t nivel_actual;
    bool habia_jugadores;
    bool subir_nivel_pendiente;

    std::unordered_map<uint32_t, ItemSuelo> items_en_suelo;
    std::unordered_map<uint32_t, std::unique_ptr<Interactuable>> interactuables;
    std::unordered_map<uint32_t, ItemDecoracion> decoraciones;
    std::vector<CambioPortalPendiente> cambios_mapa_pendientes;

    CreacionInteractuables fabrica;
    GestorCombate combate;
    GestorGranja granja;
    PersistenciaMundoMapa persistencia;

    void actualizar_jugadores(float delta_time, Jugadores& jugadores);
    void actualizar_interactuables(float delta_time, const Jugadores& jugadores, ResultadoAccionCliente& resultado);
    void limpiar_eliminados(ResultadoAccionCliente& resultado);
    void procesar_recoleccion_items(Jugadores& jugadores, ResultadoAccionCliente& resultado);

    void aplicar_danio_de_objetos(Jugadores& jugadores, ResultadoAccionCliente& resultado);
    void golpear_jugadores_con(Interactuable& objeto, Jugadores& jugadores,
                               ResultadoAccionCliente& resultado);

    bool colisiona_con_interactuables(const Hitbox& hitbox, uint32_t id_ignorado = 0) const;
    bool colisiona_con_jugadores(const Hitbox& hitbox, const Jugador* jugador_a_comparar,
                                 const Jugadores& jugadores) const;
    bool jugador_puede_ocupar(const Hitbox& hitbox, const Jugador& jugador,
                              const Jugadores& jugadores) const;
    bool colisiona_con_decoraciones(const Hitbox& hitbox) const;
    void enviar_accion(uint32_t id_personaje, AccionAnimada accion, Direccion direccion,
                       ResultadoAccionCliente& resultado);

    Interactuable* interactuable_en(const Hitbox& zona);

    void entregar_mineral(const Interactuable& roca, const Jugador& jugador,
                          ResultadoAccionCliente& resultado);

    EstadoObjeto estado_de_item(TipoObjeto tipo) const;

    void instanciar(const NivelGenerado& nivel);
    void cargar_nivel();
    void vaciar_nivel();
    void reiniciar_caverna();
    void subir_nivel(Jugadores& jugadores, ResultadoAccionCliente& resultado);
    void resolver_nivel_caverna(Jugadores& jugadores, ResultadoAccionCliente& resultado);
    void registrar_portal(const Portal& portal, const Jugador& jugador);

    bool hay_jugadores_en_mapa(const Jugadores& jugadores) const;

    uint32_t agregar_item_suelo(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos);
    
    Hitbox hitbox_de_objeto(TipoObjeto tipo, uint16_t x_tile, uint16_t y_tile) const;
    bool es_cuadro(TipoObjeto tipo) const;
    bool ubicacion_valida(TipoObjeto tipo, const Hitbox& zona) const;

    bool hay_objetos_en_lugar(const Hitbox& zona) const;
    bool hay_jugadores_en_lugar(const Hitbox& zona, const Jugadores& jugadores) const;
    Hitbox zona_de_tile(uint16_t x_tile, uint16_t y_tile) const;

    Posicion punto_aparicion_cama(const Hitbox& zona_cama) const;
    bool es_zona_reservada_cama(const Hitbox& zona) const;
    uint32_t crear_cama_en(const Hitbox& zona, const std::string& duenio,const Posicion& aparicion);

    uint32_t agregar_decoracion(TipoObjeto tipo, const Posicion& pos, const Hitbox& zona);

public:
    MundoMapa(const Mapa& mapa, const std::string& nombre_mundo_mapa,
              const ConfiguracionJuego& config, const RegistroObjetos& registro);

    void actualizar(float delta_time, Jugadores& jugadores, ResultadoAccionCliente& resultado);

    bool atacar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool regar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool picar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool cavar_en(const Hitbox& hitbox, Jugador& jugador, ResultadoAccionCliente& resultado);
    bool plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x,
                    uint16_t tile_y, ResultadoAccionCliente& resultado);
    bool colocar_decoracion(Jugador& jugador, uint8_t casillero, TipoObjeto tipo, uint16_t tile_x,
        uint16_t tile_y, const Jugadores& jugadores, ResultadoAccionCliente& resultado);

    void interactuar_con(Jugador& jugador, uint16_t x_tile, uint16_t y_tile,
                         ResultadoAccionCliente& resultado);

    void agregar_interactuable(std::unique_ptr<Interactuable> objeto);
    void eliminar_interactuable(uint32_t id);
    Interactuable* get_interactuable_por_id(uint32_t id);
    Interactuable* interactuable_en_tile(uint16_t x_tile, uint16_t y_tile);

    bool enemigo_puede_ocupar(const Hitbox& hitbox, const Enemigo& enemigo,
                          const Jugadores& jugadores) const;
    bool es_zona_libre_de_obstaculos(const Hitbox& hitbox) const;
    void establecer_suelo_tile(uint16_t tile_x, uint16_t tile_y, uint32_t nuevo_id_suelo,
                               bool es_plantable);

    bool animal_puede_ocupar(const Hitbox& hitbox, uint32_t id_animal, const Jugadores& jugadores) const;
    bool puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const;
    bool agregar_animal(TipoObjeto especie, uint8_t cantidad);
    bool vender_animales(TipoObjeto especie, uint8_t cantidad, ResultadoAccionCliente& resultado);

    void procesar_fin_de_dia(ResultadoAccionCliente& resultado);
    bool pasar_de_nivel();
    void cuidar_todos(TipoInteractuable tipo, Jugador& jugador, ResultadoAccionCliente& resultado);

    const std::string& get_nombre() const;
    const Mapa& get_mapa() const;
    uint32_t get_nivel_actual() const;
    const std::unordered_map<uint32_t, ItemSuelo>& get_items_suelo() const;
    const std::unordered_map<uint32_t, std::unique_ptr<Interactuable>>& get_interactuables() const;

    void cargar_datos(const DataMapa& datos);
    DataMapa obtener_datos() const;

    void cargar_item_suelo(const DataItemSuelo& item);
    void cargar_cultivo(const DataCultivo& data);
    void cargar_animal(const DataAnimal& data);
    void cargar_cofre(const DataCofre& data);
    void cargar_cama(const DataCama& data);
    void cargar_decoracion(const DataDecoracion& data);

    // Le manda al jugador el mapa y los objetos que hay
    void presentar_a(uint32_t id_jugador, const Posicion& llegada,
                     ResultadoAccionCliente& resultado) const;

    void soltar_item(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos,
                     ResultadoAccionCliente& resultado);

    
    Posicion asignar_cama_a(const std::string& duenio, ResultadoAccionCliente& resultado);

    std::vector<CambioPortalPendiente> get_cambios_mapa();
    std::vector<EnemigoDTO> get_enemigos_dto() const;
    std::vector<ProyectilDTO> get_proyectiles_dto() const;
    std::vector<AnimalDTO> get_animales_dto() const;
    std::vector<ObjetoAgregadoMensaje> get_objetos_agregados() const;
    std::vector<AvancePelea> get_avances_pelea();
    const std::unordered_map<uint32_t, ItemDecoracion>& get_decoraciones() const;

    MundoMapa(const MundoMapa&) = delete;
    MundoMapa& operator=(const MundoMapa&) = delete;
};

#endif