#include "gestor_comercio.h"

#include <optional>
#include <string>

#include "common/common_dtos.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

GestorComercio::GestorComercio(GestorMundos& gestor_mundos,
                               const RegistroObjetos& registro_objetos):
        gestor_mundos(gestor_mundos), registro_objetos(registro_objetos), mercado() {}

void GestorComercio::activar_beneficio_dinero() {
    mercado = Mercado{PORCENTAJE_DESCUENTO_MERCADO, PORCENTAJE_VENTA_DOBLE};
}

Npc* GestorComercio::buscar_npc_de(Jugador& jugador, ResultadoAccionCliente& resultado) {
    // obj: representacion física en el mapa (tiene la hitbox para validar distancia)
    const ObjetoMundo* obj = gestor_mundos.objeto_al_alcance(jugador);
    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());

    // Npc: lógica de negocio del comerciante
    Npc* npc = (obj != nullptr && mundo != nullptr) ? mundo->get_npcs().buscar(obj->id) : nullptr;

    if (obj == nullptr || npc == nullptr) {
        jugador.dejar_de_hablar();
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR",
                            "Acercate a un comerciante y hacele click para hablarle."});
        return nullptr;
    }

    return npc;
}



void GestorComercio::consultar_catalogo(Jugador& jugador, ResultadoAccionCliente& resultado) {
    Npc* npc = buscar_npc_de(jugador, resultado);
    if (npc != nullptr) {
        npc->consultar_catalogo(jugador, mercado, resultado);
    }
}


void GestorComercio::comprar_animales_a_marnie(Jugador& jugador, TipoObjeto animal,
                                               uint8_t cantidad,
                                               ResultadoAccionCliente& resultado) {
    if (cantidad == 0) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "Marnie",
                                        "La cantidad debe ser mayor que cero."});
        return;
    }

    MundoMapa* mundo = gestor_mundos.get_mundo(NOMBRE_MAPA_INICIAL);
    if (mundo == nullptr || !mundo->puede_agregar_animales(animal, cantidad)) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{
                        TipoChat::ERROR, "Marnie",
                        "No podes comprar esa cantidad. Revisa el limite de animales de tu granja."});
        return;
    }
    const uint32_t precio = registro_objetos[animal].precio_compra * cantidad *
                            mercado.porcentaje_compra / DIVISOR_PORCENTAJE;
    if (!jugador.gastar_oro(precio)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "Marnie",
                                        "No tenes suficiente oro. Necesitas " +
                                                std::to_string(precio) + " monedas."});
        return;
    }
    if (!mundo->agregar_animal(animal, cantidad)) {
        jugador.agregar_oro(precio);
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "Marnie",
                                        "No hay suficiente espacio libre en la granja."});
        return;
    }
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::NPC, "Marnie",
                                    "Compra exitosa: " + std::to_string(cantidad) +
                                            " animales por " + std::to_string(precio) +
                                            " monedas."});
}

void GestorComercio::comprar_a_npc(Jugador& jugador, const std::string& item, uint8_t cantidad,
                                   ResultadoAccionCliente& resultado) {
    Npc* npc = buscar_npc_de(jugador, resultado);
    if (npc == nullptr) {
        return;
    }
    if (cantidad == 0) {
        resultado.envio_error_a(jugador.get_id(), MSG_CANTIDAD_MAYOR_CERO);
        return;
    }
    const auto objeto = registro_objetos.buscar_por_nombre(item);
    if (!objeto) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "No existe ese objeto."});
        return;
    }
    if (*objeto == TipoObjeto::VACA || *objeto == TipoObjeto::GALLINA) {
        if (npc->get_tipo() != TipoObjeto::NPC_MARNIE) {
            resultado.a_jugador(jugador.get_id(),
                                MensajeChat{TipoChat::ERROR, "ERROR",
                                            "Solamente Marnie vende animales."});
            return;
        }
        comprar_animales_a_marnie(jugador, *objeto, cantidad, resultado);
        return;
    }
    npc->comprar(jugador, item, cantidad, mercado, resultado);
}


void GestorComercio::vender_animales_a_marnie(Jugador& jugador, const Npc& npc,
                                              TipoObjeto animal, uint8_t cantidad,
                                              ResultadoAccionCliente& resultado) {
    if (npc.get_tipo() != TipoObjeto::NPC_MARNIE) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "Solamente Marnie compra animales."});
        return;
    }
    if (cantidad == 0) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "Marnie",
                                        "La cantidad debe ser mayor que cero."});
        return;
    }
    MundoMapa* mundo = gestor_mundos.get_mundo(NOMBRE_MAPA_INICIAL);
    if (mundo == nullptr) {
        return;
    }
    const uint32_t precio = static_cast<uint32_t>(registro_objetos[animal].precio_venta) *
                            cantidad * mercado.porcentaje_venta / DIVISOR_PORCENTAJE;
    if (!mundo->vender_animales(animal, cantidad, resultado)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "Marnie",
                                        "No tenes suficientes animales de esa especie en la granja."});
        return;
    }
    jugador.agregar_oro(precio);
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::NPC, "Marnie",
                                    "Venta exitosa: " + std::to_string(cantidad) +
                                            " animales por " + std::to_string(precio) +
                                            " monedas."});
}

void GestorComercio::vender_a_npc(Jugador& jugador, const std::string& item, uint8_t cantidad,
                                  ResultadoAccionCliente& resultado) {
    Npc* npc = buscar_npc_de(jugador, resultado);
    if (npc == nullptr) {
        return;
    }
    if (cantidad == 0) {
        resultado.envio_error_a(jugador.get_id(), MSG_CANTIDAD_MAYOR_CERO);
        return;
    }
    const auto objeto = registro_objetos.buscar_por_nombre(item);
    if (!objeto) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "No existe ese objeto."});
        return;
    }
    if (*objeto == TipoObjeto::VACA || *objeto == TipoObjeto::GALLINA) {
        vender_animales_a_marnie(jugador, *npc, *objeto, cantidad, resultado);
        return;
    }
    npc->vender(jugador, item, cantidad, mercado, resultado);
}