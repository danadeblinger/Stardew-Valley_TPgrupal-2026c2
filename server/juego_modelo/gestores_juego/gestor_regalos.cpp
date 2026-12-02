#include "gestor_regalos.h"

#include <optional>
#include <string>

#include "common/common_dtos.h"

GestorRegalos::GestorRegalos(const RegistroObjetos& registro_objetos):
        registro_objetos(registro_objetos) {}

bool GestorRegalos::es_regalable(TipoObjeto objeto) const {
    return registro_objetos.existe(objeto) && registro_objetos[objeto].es_regalable;
}

bool GestorRegalos::estan_cerca(const Jugador& un_jugador, const Jugador& otro_jugador) const {
    return un_jugador.get_mapa() == otro_jugador.get_mapa() &&
           un_jugador.get_hitbox().distancia_a(otro_jugador.get_hitbox()) <=
                   DISTANCIA_MAXIMA_REGALO;
}

void GestorRegalos::ofrecer(uint32_t id_emisor, uint32_t id_destinatario, uint8_t casillero,
                            uint8_t cantidad, std::unordered_map<uint32_t, Jugador>& jugadores,
                            ResultadoAccionCliente& resultado) {
    if (id_emisor == id_destinatario || jugadores.find(id_emisor) == jugadores.end() ||
        jugadores.find(id_destinatario) == jugadores.end()) {
        resultado.envio_error_a(id_emisor, MSG_REGALO_NO_SE_ENCONTRO_JUGADOR);
        return;
    }
    if (regalos_pendientes.count(id_destinatario) > 0) {
        resultado.envio_error_a(id_emisor, MSG_REGALO_JUGADOR_CON_REGALO_PENDIENTE);
        return;
    }

    const Jugador& emisor = jugadores.at(id_emisor);
    const Jugador& destinatario = jugadores.at(id_destinatario);
    if (!estan_cerca(emisor, destinatario)) {
        resultado.envio_error_a(id_emisor, MSG_REGALO_LEJOS);
        return;
    }

    const std::optional<Casillero> origen = emisor.get_objeto_usado(casillero);
    if (!origen || cantidad == 0 || cantidad > origen->cantidad) {
        resultado.envio_error_a(id_emisor, MSG_REGALO_SELECCIONADO_INVALIDO);
        return;
    }
    if (!es_regalable(origen->objeto)) {
        resultado.envio_error_a(id_emisor, MSG_REGALO_HERRAMIENTAS_INVALIDO);
        return;
    }

    regalos_pendientes[id_destinatario] =
            RegaloPendiente{id_emisor, casillero, origen->objeto, origen->calidad, cantidad};

    const InfoObjeto& info = registro_objetos[origen->objeto];
    resultado.a_jugador(id_destinatario, RegaloRecibidoMensaje{id_emisor, origen->objeto,
                                                               origen->calidad, cantidad});
    resultado.envio_mensaje_a(id_destinatario, TipoChat::SISTEMA, EMISOR_REGALO,
                              emisor.get_nombre() + MSG_REGALO_OFERTA + std::to_string(cantidad) +
                                      " x " + info.nombre + MSG_REGALO_RESPONDER);
    resultado.envio_mensaje_a(id_emisor, TipoChat::SISTEMA, EMISOR_REGALO,
                              MSG_REGALO_ESPERANDO + destinatario.get_nombre() + ".");
}

// Antes de mover se verifica que el emisor todavia tenga el objeto  y que el destinatario tenga
// lugar
bool GestorRegalos::transferir(const RegaloPendiente& regalo, Jugador& emisor,
                               Jugador& destinatario, ResultadoAccionCliente& resultado) {
    const std::optional<Casillero> actual = emisor.get_objeto_usado(regalo.casillero);
    if (!actual || actual->objeto != regalo.objeto || actual->calidad != regalo.calidad ||
        actual->cantidad < regalo.cantidad) {
        resultado.envio_error_a(emisor.get_id(), MSG_REGALO_NO_DISPONIBLE_EN_INV);
        resultado.envio_error_a(destinatario.get_id(), MSG_REGALO_NO_DISPONIBLE);
        return false;
    }
    if (!destinatario.tiene_lugar_para_objeto(regalo.objeto, regalo.calidad, regalo.cantidad)) {
        resultado.envio_error_a(destinatario.get_id(), MSG_REGALO_INVENTARIO_DESTINATARIO_LLENO);
        return false;
    }

    emisor.retirar_objeto(regalo.casillero, regalo.cantidad);
    destinatario.guardar_objeto(regalo.objeto, regalo.calidad, regalo.cantidad);

    resultado.a_jugador(emisor.get_id(), InventarioActualizadoMensaje{emisor.get_inventario_dto()});
    resultado.a_jugador(destinatario.get_id(),
                        InventarioActualizadoMensaje{destinatario.get_inventario_dto()});
    return true;
}
void GestorRegalos::responder(uint32_t id_destinatario, uint32_t id_emisor, bool es_aceptado,
                              std::unordered_map<uint32_t, Jugador>& jugadores,
                              ResultadoAccionCliente& resultado) {
    auto it = regalos_pendientes.find(id_destinatario);
    if (it == regalos_pendientes.end() || it->second.id_emisor != id_emisor) {
        resultado.envio_error_a(id_destinatario, MSG_REGALO_JUGADOR_SIN_SOLICITUD);
        return;
    }

    const RegaloPendiente regalo = it->second;
    regalos_pendientes.erase(it);

    Jugador& destinatario = jugadores.at(id_destinatario);
    Jugador& emisor = jugadores.at(id_emisor);

    const bool entregado = es_aceptado && transferir(regalo, emisor, destinatario, resultado);
    resultado.a_jugador(id_emisor, ResultadoRegaloMensaje{entregado, destinatario.get_nombre()});
}


// El objeto que se quiere regalar no sale del inventario hasta que se acepta, asi que si se
// desconecta un jugador alcanza con eliminar regalos pendientes de quien se va (como destinatario o
// como emisor)
void GestorRegalos::al_desconectar_jugador(uint32_t id_jugador) {
    regalos_pendientes.erase(id_jugador);

    for (auto it = regalos_pendientes.begin(); it != regalos_pendientes.end();) {
        if (it->second.id_emisor == id_jugador) {
            it = regalos_pendientes.erase(it);
        } else {
            ++it;
        }
    }
}
