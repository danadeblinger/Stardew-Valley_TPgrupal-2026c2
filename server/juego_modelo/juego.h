#ifndef JUEGO_H
#define JUEGO_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/gestores_juego/gestor_centro_comunitario.h"
#include "server/juego_modelo/gestores_juego/gestor_cheats.h"
#include "server/juego_modelo/gestores_juego/gestor_comercio.h"
#include "server/juego_modelo/gestores_juego/gestor_regalos.h"
#include "server/juego_modelo/gestores_juego/gestor_tiempo.h"
#include "server/juego_modelo/mapas/gestores/gestor_mapas.h"
#include "server/juego_modelo/mapas/gestores/gestor_mundos.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/RNG.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/juego_modelo/utiles/registro_objetos.h"

class Juego {
private:
    GestorMundos gestor_mundos;
    const std::string nombre_mundo;
    const RegistroObjetos& registro_objetos;
    const ConfiguracionJuego& config;
    std::unordered_map<uint32_t, Jugador> jugadores;
    RNG rng;
    std::optional<DataPartida> partida_guardada;

    GestorRegalos gestor_regalos;
    GestorComercio gestor_comercio;
    GestorCentroComunitario gestor_centro;
    GestorTiempo gestor_tiempo;
    GestorCheats gestor_cheats;

    Jugador& cargar_jugador(uint32_t id_jugador, const DataJugador& guardado);
    Jugador& crear_jugador_nuevo(uint32_t id_jugador, const std::string& nombre_personaje,
                                 EstiloPelo estilo_pelo, const ColorRopa& ropa = ColorRopa{});

    Jugador* buscar_jugador(uint32_t id);

    std::optional<uint32_t> buscar_id_por_nombre(const std::string& nombre) const;

    bool hay_jugador_cerca(const Posicion& punto, const std::string& nombre_mundo) const;
    Posicion elegir_spawn(const MundoMapa& mundo) const;

    std::optional<uint32_t> buscar_jugador_en_tile(const Jugador& emisor, uint16_t x_tile,
                                                   uint16_t y_tile) const;

    void notificar_ingreso_jugador(const Jugador& nuevo, ResultadoAccionCliente& resultado) const;
    bool intentar_regalar_a_jugador(const Jugador& jugador, uint8_t casillero, TipoObjeto en_mano,
                                    uint16_t x_tile, uint16_t y_tile,
                                    ResultadoAccionCliente& resultado);
    void aplicar_objeto_de_inventario(Jugador& jugador, uint8_t casillero, TipoObjeto objeto,
                                      MundoMapa& mundo, uint16_t x_tile, uint16_t y_tile,
                                      ResultadoAccionCliente& resultado);
    void guardar_jugadores_en_partida(DataPartida& data) const;

    void despertar_jugador(Jugador& jugador, ResultadoAccionCliente& resultado);
    void iniciar_nuevo_dia(ResultadoAccionCliente& resultado);


public:
    explicit Juego(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos,
                   const ConfiguracionJuego& config, std::optional<DataPartida> data);

    ResultadoAccionCliente crear_jugador(uint32_t id_jugador, const std::string& nombre_personaje,
                                         EstiloPelo estilo_pelo,
                                         const ColorRopa& ropa = ColorRopa{});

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
    ResultadoAccionCliente comprar_a_npc(uint32_t id_jugador, const std::string& item,
                                         uint8_t cantidad);
    ResultadoAccionCliente vender_a_npc(uint32_t id_jugador, const std::string& item,
                                        uint8_t cantidad);
    ResultadoAccionCliente aplicar_cheat(uint32_t id_jugador, const CheatMensaje& cheat);

    ResultadoAccionCliente agregar_a_set(uint32_t id_jugador, const std::string& item,
                                         uint16_t cantidad);
    ResultadoAccionCliente consultar_set(uint32_t id_jugador);

    DataPartida obtener_datos();
    ResultadoAccionCliente dormir(uint32_t id_jugador);

    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;
};

#endif
