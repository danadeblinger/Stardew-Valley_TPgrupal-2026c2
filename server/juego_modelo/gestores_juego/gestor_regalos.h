#ifndef GESTOR_REGALOS_H
#define GESTOR_REGALOS_H

#include <cstdint>
#include <unordered_map>

#include "common/common_constantes.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/registro_objetos.h"

struct RegaloPendiente {
    uint32_t id_emisor;
    uint8_t casillero;  // donde esta el objeto en el inventario del emisor
    TipoObjeto objeto;
    Calidad calidad;
    uint8_t cantidad;
};
class GestorRegalos {
private:
    const RegistroObjetos& registro_objetos;
    // Mapea al receptor con el regalo que tiene pendiente de aceptar/rechazar
    std::unordered_map<uint32_t, RegaloPendiente> regalos_pendientes;

    bool estan_cerca(const Jugador& jugador, const Jugador& otro_jugador) const;
    bool transferir(const RegaloPendiente& regalo, Jugador& emisor, Jugador& destinatario,
                    ResultadoAccionCliente& resultado);

public:
    explicit GestorRegalos(const RegistroObjetos& registro_objetos);

    bool es_regalable(TipoObjeto objeto) const;

    void ofrecer(uint32_t id_emisor, uint32_t id_destinatario, uint8_t casillero, uint8_t cantidad,
                 std::unordered_map<uint32_t, Jugador>& jugadores,
                 ResultadoAccionCliente& resultado);

    void responder(uint32_t id_destinatario, uint32_t id_emisor, bool es_aceptado,
                   std::unordered_map<uint32_t, Jugador>& jugadores,
                   ResultadoAccionCliente& resultado);

    void al_desconectar_jugador(uint32_t id_jugador);

    GestorRegalos(const GestorRegalos&) = delete;
    GestorRegalos& operator=(const GestorRegalos&) = delete;
};

#endif
