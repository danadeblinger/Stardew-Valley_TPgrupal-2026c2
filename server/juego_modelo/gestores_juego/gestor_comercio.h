#ifndef GESTOR_COMERCIO_H
#define GESTOR_COMERCIO_H

#include <cstdint>
#include <string>

#include "common/common_constantes.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/interactuables/npc.h"
#include "server/juego_modelo/mapas/gestores/gestor_mundos.h"
#include "server/juego_modelo/progreso/mercado.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/registro_objetos.h"

class GestorComercio {
private:
    GestorMundos& gestor_mundos;
    const RegistroObjetos& registro_objetos;
    Mercado mercado;

    Npc* buscar_npc_de(Jugador& jugador, ResultadoAccionCliente& resultado);
    void comprar_animales_a_marnie(Jugador& jugador, TipoObjeto animal, uint8_t cantidad,
                                   ResultadoAccionCliente& resultado);
    void vender_animales_a_marnie(Jugador& jugador, const Npc& npc, TipoObjeto animal,
                                  uint8_t cantidad, ResultadoAccionCliente& resultado);

public:
    GestorComercio(GestorMundos& gestor_mundos, const RegistroObjetos& registro_objetos);

    void activar_beneficio_dinero();
    void consultar_catalogo(Jugador& jugador, ResultadoAccionCliente& resultado);
    void comprar_a_npc(Jugador& jugador, const std::string& item, uint8_t cantidad,
                       ResultadoAccionCliente& resultado);
    void vender_a_npc(Jugador& jugador, const std::string& item, uint8_t cantidad,
                      ResultadoAccionCliente& resultado);

    GestorComercio(const GestorComercio&) = delete;
    GestorComercio& operator=(const GestorComercio&) = delete;
};

#endif
