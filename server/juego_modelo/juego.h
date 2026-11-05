#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include <unordered_map>

#include "gestor_mapas.h"
#include "common/common_dtos.h"
#include <vector>
#include "jugador.h"
#include "resultado_mensaje_cliente.h"
#include "registro_objetos.h"


//Para los regalos pendientes
struct RegaloPendiente {
    uint32_t id_emisor;
    TipoObjeto objeto;
    Calidad calidad;
    uint8_t cantidad;
};

class Juego {
private:
    const GestorMapas& gestor_mapas;  
    const RegistroObjetos& registro_objetos; 
    std::unordered_map<uint32_t, Jugador> jugadores;

    // Mapea al receptor con el regalo que tiene pendiente de aceptar/rechazar
    std::unordered_map<uint32_t, RegaloPendiente> regalos_pendientes;

    bool hay_jugador_cerca(const Posicion& punto) const;
    Posicion elegir_spawn(const Mapa& mapa) const;

    bool colisiona_con_otra_personaje(uint32_t id, const std::string& nombre_mapa, const Hitbox& hitbox_futura) const;
    std::optional<uint32_t> buscar_id_por_nombre(const std::string& nombre) const ;

    void manejo_desconexion_jugador_regalo(std::uint32_t id_jugador);
public:
    explicit Juego(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos);

    ResultadoMensajeCliente crear_jugador(uint32_t id_jugador, const std::string& nombre_personaje);
    void remover_jugador(uint32_t id_jugador);

    void iniciar_movimiento_jugador(uint32_t id_jugador, Direccion direccion);
    void detener_movimiento_jugador(uint32_t id_jugador);

    ResultadoMensajeCliente chat_publico(uint32_t id_emisor, const std::string& texto);
    ResultadoMensajeCliente chat_privado(uint32_t id_emisor, const std::string& destinatario, const std::string& texto);


    ResultadoMensajeCliente ofrecer_regalo(uint32_t id_emisor, uint32_t id_destinatario, uint8_t casillero, uint8_t cantidad);
    ResultadoMensajeCliente responder_regalo(uint32_t id_destinatario, uint32_t id_emisor, bool es_aceptado);

    std::vector<uint32_t> ids_en_mapa(const std::string& nombre_mapa) const;
    std::vector<uint32_t> ids_jugadores() const;
    JuegoSnapshot get_snapshot() const;

    
    ResultadoMensajeCliente actualizar(float delta_time);
};

#endif
