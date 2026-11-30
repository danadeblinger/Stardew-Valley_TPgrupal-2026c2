#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "common/common_dtos.h"
#include "mapas/mundo_mapa.h"
#include "server/juego_modelo/configuracion_juego.h"

#include "RNG.h"
#include "gestor_mapas.h"
#include "jugador.h"
#include "registro_objetos.h"
#include "reloj.h"
#include "resultado_accion_cliente.h"
#include "gestor_mundos.h"
#include "centro_comunitario.h"
#include "mercado.h"

// Para los regalos pendientes
struct RegaloPendiente {
    uint32_t id_emisor;
    TipoObjeto objeto;
    Calidad calidad;
    uint8_t cantidad;
};

class Juego {
private:
    GestorMundos gestor_mundos;
    const RegistroObjetos& registro_objetos;
    const ConfiguracionJuego& config;
    Reloj reloj;
    std::unordered_map<uint32_t, Jugador> jugadores;
    RNG rng;
    std::unordered_set<uint32_t> confirmaron_fin_dia;  // ids jugadores que dieron ok
    // std::unordered_set<uint32_t> durmieron_en_cama;    // ids de jugadores que estan en la cama    
    std::optional<DataPartida> partida_guardada;

    // Mapea al receptor con el regalo que tiene pendiente de aceptar/rechazar
    std::unordered_map<uint32_t, RegaloPendiente> regalos_pendientes;

    CentroComunitario centro_comunitario;
    Mercado mercado;
    bool beneficio_dinero_pendiente = false;

    Jugador& cargar_jugador(uint32_t id_jugador, const DataJugador& guardado);
    Jugador& crear_jugador_nuevo(
        uint32_t id_jugador, const std::string& nombre_personaje, EstiloPelo estilo_pelo);
    
    Jugador* buscar_jugador(uint32_t id);
    Interactuable* buscar_npc_de(Jugador& jugador, ResultadoAccionCliente& resultado);
    void vender_animales_a_marnie(Jugador& jugador, Interactuable& npc, TipoObjeto animal, uint8_t cantidad, ResultadoAccionCliente& resultado);
    void comprar_animales_a_marnie(Jugador& jugador, TipoObjeto animal, uint8_t cantidad, ResultadoAccionCliente& resultado);

    
    std::optional<uint32_t> buscar_id_por_nombre(const std::string& nombre) const;


    void manejo_desconexion_jugador_regalo(std::uint32_t id_jugador);

    void empezar_nuevo_dia(ResultadoAccionCliente& resultado);
    void despertar_jugador(Jugador& jugador, ResultadoAccionCliente& resultado);

   
    bool jugadores_estan_inconscientes() const;
    bool todos_terminaron_el_dia() const;

    bool todos_confirmaron() const;
  
    bool hay_jugador_cerca(const Posicion& punto, const std::string& nombre_mundo) const;
    Posicion elegir_spawn(const MundoMapa& mundo) const;

    bool es_regalable(TipoObjeto objeto) const;
    bool estan_cerca_para_regalo(const Jugador& uno, const Jugador& otro) const;

    std::optional<uint32_t> buscar_jugador_en_tile(const Jugador& emisor, uint16_t x_tile, uint16_t y_tile) const;

    void cheat_modificar_recurso(Jugador& jugador, const CheatMensaje& cheat, ResultadoAccionCliente& resultado);
    void cheat_completar(Jugador& jugador, ObjetivoCheat objetivo, ResultadoAccionCliente& resultado);
    void cheat_pasar_de_nivel(Jugador& jugador, ResultadoAccionCliente& resultado);
    void cheat_cuidar(Jugador& jugador, ObjetivoCheat objetivo, ResultadoAccionCliente& resultado);
    void cheat_completar_set(Jugador& jugador, IdSet id_set, ResultadoAccionCliente& resultado);
    void cheat_completar_todos(Jugador& jugador, ResultadoAccionCliente& resultado);
    void cheat_completar_dia(Jugador& jugador, ResultadoAccionCliente& resultado);
    void responder_cheat(const Jugador& jugador, TipoChat tipo, const std::string& texto, ResultadoAccionCliente& resultado) const;

    std::optional<IdSet> buscar_set_de(Jugador& jugador, ResultadoAccionCliente& resultado);
    uint32_t donar_al_set(Jugador& jugador, IdSet id_set, const std::string& item, uint32_t cantidad);

    void premiar_set_completado(IdSet id_set, ResultadoAccionCliente& resultado);
    void entregar_premio(IdSet id_set, Jugador& jugador, ResultadoAccionCliente& resultado);
    void premiar_semillas(Jugador& jugador);
    void premiar_animales(Jugador& jugador);
    void entregar_animales(Jugador& jugador, TipoObjeto especie, uint8_t cantidad);

    void procesar_avances_pelea(ResultadoAccionCliente& resultado);

public:
    explicit Juego(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos,
                   const ConfiguracionJuego& config, std::optional<DataPartida> data);

    ResultadoAccionCliente crear_jugador(
        uint32_t id_jugador, const std::string& nombre_personaje, EstiloPelo estilo_pelo);

    void iniciar_movimiento_jugador(uint32_t id_jugador, Direccion direccion);
    void detener_movimiento_jugador(uint32_t id_jugador);

    ResultadoAccionCliente iniciar_defensa_jugador(uint32_t id_jugador, uint8_t casillero);
    ResultadoAccionCliente detener_defensa_jugador(uint32_t id_jugador);

    ResultadoAccionCliente chat_publico(uint32_t id_emisor, const std::string& texto);
    ResultadoAccionCliente chat_privado(uint32_t id_emisor, const std::string& destinatario,
                                        const std::string& texto);

    ResultadoAccionCliente ofrecer_regalo(uint32_t id_emisor, uint32_t id_destinatario,
                                          uint8_t casillero, uint8_t cantidad);
    ResultadoAccionCliente responder_regalo(uint32_t id_destinatario, uint32_t id_emisor,
                                            bool es_aceptado);


    ResultadoAccionCliente interactuar(uint32_t id_jugador, uint16_t x_tile, uint16_t y_tile);
    ResultadoAccionCliente usar_objeto(uint32_t id_jugador, uint8_t casillero, uint16_t x_tile,
                                       uint16_t y_tile);


    ResultadoAccionCliente depositar_en_cofre(uint32_t id_jugador, uint32_t id_cofre,
                                              uint8_t casillero, uint8_t cantidad);
    ResultadoAccionCliente retirar_de_cofre(uint32_t id_jugador, uint32_t id_cofre,
                                            uint8_t casillero, uint8_t cantidad);

    std::vector<uint32_t> ids_en_mapa(const std::string& nombre_mapa) const;
    std::vector<std::string> nombres_mapas() const;
    JuegoSnapshot get_snapshot(const std::string& nombre_mapa) const;

    ResultadoAccionCliente actualizar(float delta_time);

    ResultadoAccionCliente remover_jugador(uint32_t id);
    ResultadoAccionCliente confirmar_fin_dia(uint32_t id_jugador);

    ResultadoAccionCliente consultar_catalogo(uint32_t id_jugador);
    ResultadoAccionCliente comprar_a_npc(uint32_t id_jugador, const std::string& item, uint8_t cantidad);
    ResultadoAccionCliente vender_a_npc(uint32_t id_jugador, const std::string& item, uint8_t cantidad);
    ResultadoAccionCliente aplicar_cheat(uint32_t id_jugador, const CheatMensaje& cheat);
    
    ResultadoAccionCliente agregar_a_set(uint32_t id_jugador, const std::string& item, uint16_t cantidad);
    ResultadoAccionCliente consultar_set(uint32_t id_jugador);

    DataPartida obtener_datos() const;
    ResultadoAccionCliente dormir(uint32_t id_jugador);

    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;
};

#endif
