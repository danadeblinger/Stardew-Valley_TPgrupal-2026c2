#include "gestor_centro_comunitario.h"

#include <stdexcept>

#include "common/common_dtos.h"
#include "server/juego_modelo/mapas/caverna/avance_pelea.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

GestorCentroComunitario::GestorCentroComunitario(GestorMundos& gestor_mundos,
                                                 const RegistroObjetos& registro_objetos):
        centro_comunitario(registro_objetos),
        gestor_mundos(gestor_mundos),
        registro_objetos(registro_objetos) {}

bool GestorCentroComunitario::cargar_datos(const std::vector<DataSetComunitario>& sets) {
    centro_comunitario.cargar_datos(sets);
    return centro_comunitario.esta_completo(IdSet::DINERO);
}

std::vector<DataSetComunitario> GestorCentroComunitario::obtener_datos() const {
    return centro_comunitario.obtener_datos();
}

std::optional<IdSet> GestorCentroComunitario::buscar_set_de(Jugador& jugador,
                                                            ResultadoAccionCliente& resultado) {
    const ObjetoMundo* mueble = gestor_mundos.objeto_al_alcance(jugador);
    const MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    const std::optional<IdSet> id_set =
            (mueble != nullptr && mundo != nullptr)
                    ? mundo->get_objetos_fijos().obtener_set(mueble->id)
                    : std::nullopt;

    if (!id_set) {
        jugador.dejar_de_hablar();
        resultado.envio_error_a(jugador.get_id(), MSG_SET_SIN_MUEBLE);
        return std::nullopt;
    }
    return id_set;
}


void GestorCentroComunitario::consultar_set(Jugador& jugador, ResultadoAccionCliente& resultado) {
    const std::optional<IdSet> id_set = buscar_set_de(jugador, resultado);
    if (id_set) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::SISTEMA, EMISOR_CENTRO, centro_comunitario.describir(*id_set)});
    }
}

uint32_t GestorCentroComunitario::donar_al_set(Jugador& jugador, IdSet id_set,
                                               const std::string& item, uint32_t cantidad) {
    if (id_set == IdSet::DINERO) {
        return (item == NOMBRE_ITEM_MONEDAS) ? centro_comunitario.donar_monedas(jugador, cantidad)
                                             : 0;
    }
    const std::optional<TipoObjeto> objeto = registro_objetos.buscar_por_nombre(item);
    return objeto ? centro_comunitario.donar_objeto(jugador, id_set, *objeto, cantidad) : 0;
}

void GestorCentroComunitario::agregar_a_set(Jugador& jugador, const std::string& item,
                                            uint16_t cantidad,
                                            std::unordered_map<uint32_t, Jugador>& jugadores,
                                            ResultadoAccionCliente& resultado) {
    const std::optional<IdSet> id_set = buscar_set_de(jugador, resultado);
    if (!id_set) {
        return;
    }

    if (centro_comunitario.esta_completo(*id_set)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", MSG_SET_YA_COMPLETO});
        return;
    }

    if (*id_set == IdSet::PELEA) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR", MSG_SET_SE_COMPLETA_PELEANDO});
        return;
    }

    const uint32_t donado = donar_al_set(jugador, *id_set, item, cantidad);
    if (donado == 0) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", MSG_SET_NO_SIRVE});
        return;
    }

    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    resultado.a_todos(MensajeChat{TipoChat::SISTEMA, EMISOR_CENTRO,
                                  jugador.get_nombre() + MSG_SET_DONO + std::to_string(donado) +
                                          " x " + item});

    if (centro_comunitario.esta_completo(*id_set)) {
        premiar_set_completado(*id_set, jugadores, resultado);
    }
}

bool GestorCentroComunitario::esta_completo(IdSet id_set) const {
    return centro_comunitario.esta_completo(id_set);
}

void GestorCentroComunitario::completar(IdSet id_set,
                                        std::unordered_map<uint32_t, Jugador>& jugadores,
                                        ResultadoAccionCliente& resultado) {
    centro_comunitario.completar(id_set);
    premiar_set_completado(id_set, jugadores, resultado);
}

void GestorCentroComunitario::completar_todos(std::unordered_map<uint32_t, Jugador>& jugadores,
                                              ResultadoAccionCliente& resultado) {
    for (std::size_t i = 0; i < CANTIDAD_SETS; ++i) {
        const IdSet id_set = static_cast<IdSet>(i);
        if (!centro_comunitario.esta_completo(id_set)) {
            centro_comunitario.completar(id_set);
            premiar_set_completado(id_set, jugadores, resultado);
        }
    }
}

// reparte el premio a todos
void GestorCentroComunitario::premiar_set_completado(
        IdSet id_set, std::unordered_map<uint32_t, Jugador>& jugadores,
        ResultadoAccionCliente& resultado) {
    resultado.a_todos(MensajeChat{TipoChat::SET_COMPLETADO, EMISOR_CENTRO,
                                  MSG_SET_COMPLETADO + centro_comunitario.get_nombre(id_set)});
    for (auto& [id, jugador]: jugadores) {
        entregar_premio(id_set, jugador, resultado);
    }

    if (id_set == IdSet::DINERO) {
        beneficio_dinero_pendiente = true;  // se activa al empezar el dia sig
    }

    if (centro_comunitario.todos_completos()) {
        resultado.a_todos(JuegoCompletadoMensaje{});
    }
}

void GestorCentroComunitario::entregar_premio(IdSet id_set, Jugador& jugador,
                                              ResultadoAccionCliente& resultado) {
    switch (id_set) {
        case IdSet::CULTIVOS:
            premiar_semillas(jugador);
            break;
        case IdSet::METALES:
            jugador.agregar_oro(PREMIO_METALES_ORO);
            break;
        case IdSet::ANIMALES:
            premiar_animales(jugador);
            break;
        case IdSet::PELEA:
            jugador.mejorar_vida_y_energia();
            break;
        case IdSet::DINERO:
            break;  // el beneficio de precios empieza al dia sig
        default:
            throw std::invalid_argument("Set comunitario desconocido");
    }
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
}

// Si no entran en el inventario se compensa con el precio de compra en oro
void GestorCentroComunitario::premiar_semillas(Jugador& jugador) {
    const TipoObjeto semillas[] = {TipoObjeto::SEMILLA_FRUTILLA, TipoObjeto::SEMILLA_CEBOLLA_VERDEO,
                                   TipoObjeto::SEMILLA_PAPA, TipoObjeto::SEMILLA_CALABAZA};
    for (const TipoObjeto semilla: semillas) {
        if (!jugador.guardar_objeto(semilla, Calidad::BASE, PREMIO_SEMILLAS_POR_TIPO)) {
            jugador.agregar_oro(registro_objetos[semilla].precio_compra *
                                PREMIO_SEMILLAS_POR_TIPO);
        }
    }
}

void GestorCentroComunitario::premiar_animales(Jugador& jugador) {
    entregar_animales(jugador, TipoObjeto::VACA, PREMIO_VACAS);
    entregar_animales(jugador, TipoObjeto::GALLINA, PREMIO_GALLINAS);
}

// Si la granja ya esta al tope o no hay lugar se paga el precio del animal
void GestorCentroComunitario::entregar_animales(Jugador& jugador, TipoObjeto especie,
                                                uint8_t cantidad) {
    MundoMapa* granja = gestor_mundos.get_mundo(NOMBRE_MAPA_INICIAL);
    if (granja != nullptr && granja->agregar_animal(especie, cantidad)) {
        return;
    }
    jugador.agregar_oro(registro_objetos[especie].precio_compra * cantidad);
}

void GestorCentroComunitario::procesar_avances_pelea(
        std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado) {
    for (const AvancePelea& avance: gestor_mundos.recoger_avances_pelea()) {
        if (centro_comunitario.registrar_maximo(IdSet::PELEA, avance.indice_requisito,
                                                avance.valor)) {
            premiar_set_completado(IdSet::PELEA, jugadores, resultado);
        }
    }
}

bool GestorCentroComunitario::al_empezar_nuevo_dia() {
    if (beneficio_dinero_pendiente) {
        beneficio_dinero_pendiente = false;
        return true;
    }
    return false;
}
