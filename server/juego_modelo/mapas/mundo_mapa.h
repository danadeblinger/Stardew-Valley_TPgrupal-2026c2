#ifndef MUNDO_MAPA_H
#define MUNDO_MAPA_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/caverna/avance_pelea.h"
#include "server/juego_modelo/mapas/caverna/nivel_caverna.h"
#include "server/juego_modelo/mapas/estructura/mapa.h"
#include "server/juego_modelo/mapas/gestores/colisiones_mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_combate.h"
#include "server/juego_modelo/mapas/gestores/gestor_decoraciones.h"
#include "server/juego_modelo/mapas/gestores/gestor_granja.h"
#include "server/juego_modelo/mapas/gestores/gestor_items_suelo.h"
#include "server/juego_modelo/mapas/objetos/cofres.h"
#include "server/juego_modelo/mapas/objetos/minerales.h"
#include "server/juego_modelo/mapas/objetos/npcs.h"
#include "server/juego_modelo/mapas/objetos/objetos_fijos.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"
#include "server/juego_modelo/mapas/objetos/trampas.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/RNG.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/juego_modelo/utiles/registro_objetos.h"
#include "server/persistencia/datos_persistencia.h"

struct CambioPortalPendiente {
    uint32_t id_jugador;
    std::string mapa_origen;
    std::string mapa_destino;
    Posicion llegada;
};

class MundoMapa {
private:
    Mapa mapa;
    const ConfiguracionJuego& config;
    const RegistroObjetos& registro;
    std::string nombre;
    RNG rng;

    ObjetosMundo objetos;
    Cofres cofres;
    ObjetosFijos objetos_fijos;
    Trampas trampas;
    Npcs npcs;

    GestorItemsSuelo items_suelo;
    GestorDecoraciones decoraciones;
    ColisionesMapa colisiones;
    GestorCombate combate;
    Minerales minerales;
    GestorGranja granja;
    NivelCaverna caverna;

    std::vector<CambioPortalPendiente> cambios_mapa_pendientes;

    void actualizar_jugadores(float delta_time,
                              std::unordered_map<uint32_t, Jugador>& jugadores);
    bool jugador_puede_ocupar(const Hitbox& hitbox, const Jugador& jugador,
                              const std::unordered_map<uint32_t, Jugador>& jugadores) const;
    void registrar_portal(const Portal& portal, const Jugador& jugador);
    Hitbox zona_de_tile(uint16_t x_tile, uint16_t y_tile) const;
    ObjetoMundo* objeto_en_tile(uint16_t x_tile, uint16_t y_tile);

public:
    MundoMapa(const Mapa& mapa, const std::string& nombre_mundo_mapa,
              const ConfiguracionJuego& config, const RegistroObjetos& registro);

    void actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                    ResultadoAccionCliente& resultado);

    bool atacar_en(const Hitbox& zona, const Jugador& jugador, ResultadoAccionCliente& resultado);
    bool trabajar_en(const Hitbox& zona, TipoObjeto herramienta, Jugador& jugador,
                     ResultadoAccionCliente& resultado);
    bool cavar_en(const Hitbox& hitbox, const Jugador& jugador, ResultadoAccionCliente& resultado);
    bool plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x,
                    uint16_t tile_y, ResultadoAccionCliente& resultado);
    bool colocar_decoracion(Jugador& jugador, uint8_t casillero, TipoObjeto tipo, uint16_t tile_x,
                            uint16_t tile_y, const std::unordered_map<uint32_t, Jugador>& jugadores,
                            ResultadoAccionCliente& resultado);

    void interactuar_con(Jugador& jugador, uint16_t x_tile, uint16_t y_tile,
                         ResultadoAccionCliente& resultado);

    bool puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const;
    bool agregar_animal(TipoObjeto especie, uint8_t cantidad);
    bool vender_animales(TipoObjeto especie, uint8_t cantidad, ResultadoAccionCliente& resultado);

    void procesar_fin_de_dia();
    bool pasar_de_nivel();
    void cuidar_cultivos(Jugador& jugador, ResultadoAccionCliente& resultado);
    void cuidar_animales(Jugador& jugador, ResultadoAccionCliente& resultado);

    const std::string& get_nombre() const;
    const Mapa& get_mapa() const;
    uint32_t get_nivel_actual() const;

    void cargar_datos(const DataMapa& datos);
    DataMapa obtener_datos() const;

    void presentar_a(uint32_t id_jugador, const Posicion& llegada,
                     ResultadoAccionCliente& resultado) const;

    Posicion asignar_cama_a(const std::string& duenio, ResultadoAccionCliente& resultado);
    bool es_interaccion(uint16_t x_tile, uint16_t y_tile, TipoObjeto en_mano);
    const ObjetoMundo* buscar_objeto(uint32_t id) const;

    std::vector<CambioPortalPendiente> get_cambios_mapa();
    std::vector<EnemigoDTO> get_enemigos_dto() const;
    std::vector<ProyectilDTO> get_proyectiles_dto() const;
    std::vector<AnimalDTO> get_animales_dto() const;
    std::vector<ObjetoAgregadoMensaje> get_objetos_agregados() const;
    std::vector<AvancePelea> get_avances_pelea();

    const ObjetosFijos& get_objetos_fijos() const;
    Cofres& get_cofres();
    Npcs& get_npcs();

    MundoMapa(const MundoMapa&) = delete;
    MundoMapa& operator=(const MundoMapa&) = delete;
};

#endif