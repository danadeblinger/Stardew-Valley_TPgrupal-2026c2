#include "gestor_cheats.h"

#include "server/juego_modelo/mapas/mundo_mapa.h"

GestorCheats::GestorCheats(GestorMundos& gestor_mundos, GestorCentroComunitario& gestor_centro,
                           GestorTiempo& gestor_tiempo):
        gestor_mundos(gestor_mundos),
        gestor_centro(gestor_centro),
        gestor_tiempo(gestor_tiempo) {}

void GestorCheats::responder(const Jugador& jugador, TipoChat tipo, const std::string& texto,
                             ResultadoAccionCliente& resultado) const {
    resultado.a_jugador(jugador.get_id(), MensajeChat{tipo, EMISOR_CHEAT, texto});
}

bool GestorCheats::aplicar(Jugador& jugador, const CheatMensaje& cheat,
                           std::unordered_map<uint32_t, Jugador>& jugadores,
                           ResultadoAccionCliente& resultado) {
    switch (cheat.accion) {
        case AccionCheat::AGREGAR:
        case AccionCheat::QUITAR:
            modificar_recurso(jugador, cheat, resultado);
            return false;
        case AccionCheat::COMPLETAR:
            return completar(jugador, cheat.objetivo, jugadores, resultado);
        case AccionCheat::CUIDAR:
            cuidar(jugador, cheat.objetivo, resultado);
            return false;
        default:
            responder(jugador, TipoChat::ERROR, MSG_CHEAT_INVALIDO, resultado);
            return false;
    }
}

void GestorCheats::modificar_recurso(Jugador& jugador, const CheatMensaje& cheat,
                                     ResultadoAccionCliente& resultado) {
    if (cheat.cantidad == 0 || cheat.cantidad > CANTIDAD_MAXIMA_CHAT) {
        responder(jugador, TipoChat::ERROR,
                  MSG_CHEAT_CANTIDAD + std::to_string(CANTIDAD_MAXIMA_CHAT) + ".", resultado);
        return;
    }

    const bool es_agregado = (cheat.accion == AccionCheat::AGREGAR);
    switch (cheat.objetivo) {
        case ObjetivoCheat::ORO:
            if (es_agregado) {
                jugador.agregar_oro(cheat.cantidad);
            } else {
                jugador.quitar_oro(cheat.cantidad);
            }
            break;
        case ObjetivoCheat::VIDA:
            if (es_agregado) {
                jugador.agregar_vida(cheat.cantidad);
            } else {
                jugador.quitar_vida(cheat.cantidad);
            }
            break;
        case ObjetivoCheat::ENERGIA:
            if (es_agregado) {
                jugador.agregar_energia(cheat.cantidad);
            } else {
                jugador.quitar_energia(cheat.cantidad);
            }
            break;
        default:
            responder(jugador, TipoChat::ERROR, MSG_CHEAT_INVALIDO, resultado);
            return;
    }
    responder(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

bool GestorCheats::completar(Jugador& jugador, ObjetivoCheat objetivo,
                             std::unordered_map<uint32_t, Jugador>& jugadores,
                             ResultadoAccionCliente& resultado) {
    switch (objetivo) {
        case ObjetivoCheat::NIVEL_MAZMORRA:
            pasar_de_nivel(jugador, resultado);
            return false;
        case ObjetivoCheat::SET_PELEA:
            completar_set(jugador, IdSet::PELEA, jugadores, resultado);
            return false;
        case ObjetivoCheat::SET_MINERALES:
            completar_set(jugador, IdSet::METALES, jugadores, resultado);
            return false;
        case ObjetivoCheat::SET_CULTIVOS:
            completar_set(jugador, IdSet::CULTIVOS, jugadores, resultado);
            return false;
        case ObjetivoCheat::SET_ANIMALES:
            completar_set(jugador, IdSet::ANIMALES, jugadores, resultado);
            return false;
        case ObjetivoCheat::SET_DINERO:
            completar_set(jugador, IdSet::DINERO, jugadores, resultado);
            return false;
        case ObjetivoCheat::TODOS_LOS_SETS:
            completar_todos(jugador, jugadores, resultado);
            return false;
        case ObjetivoCheat::DIA:
            completar_dia(jugador, jugadores, resultado);
            return true;
        default:
            responder(jugador, TipoChat::ERROR, MSG_CHEAT_INVALIDO, resultado);
            return false;
    }
}

void GestorCheats::completar_set(const Jugador& jugador, IdSet id_set,
                                 std::unordered_map<uint32_t, Jugador>& jugadores,
                                 ResultadoAccionCliente& resultado) {
    if (gestor_centro.esta_completo(id_set)) {
        responder(jugador, TipoChat::ERROR, MSG_CHEAT_SET_YA_COMPLETO, resultado);
        return;
    }
    gestor_centro.completar(id_set, jugadores, resultado);
    responder(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

void GestorCheats::completar_todos(const Jugador& jugador,
                                   std::unordered_map<uint32_t, Jugador>& jugadores,
                                   ResultadoAccionCliente& resultado) {
    gestor_centro.completar_todos(jugadores, resultado);
    responder(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

void GestorCheats::completar_dia(const Jugador& jugador,
                                 std::unordered_map<uint32_t, Jugador>& jugadores,
                                 ResultadoAccionCliente& resultado) {
    for (auto& [id, j]: jugadores) {
        if (!j.esta_inconsciente()) {
            j.dormir();
        }
    }
    gestor_tiempo.empezar_nuevo_dia();
    responder(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}
void GestorCheats::pasar_de_nivel(Jugador& jugador, ResultadoAccionCliente& resultado) {
    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    if (mundo == nullptr || !mundo->pasar_de_nivel()) {
        responder(jugador, TipoChat::ERROR, MSG_CHEAT_SIN_NIVEL, resultado);
        return;
    }
    responder(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

void GestorCheats::cuidar(Jugador& jugador, ObjetivoCheat objetivo,
                          ResultadoAccionCliente& resultado) {
    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    if (mundo == nullptr || !mundo->get_mapa().es_granja()) {
        responder(jugador, TipoChat::ERROR, MSG_CHEAT_FUERA_DE_GRANJA, resultado);
        return;
    }
    switch (objetivo) {
        case ObjetivoCheat::GRANJA_CULTIVOS:
            mundo->cuidar_cultivos(jugador, resultado);
            break;
        case ObjetivoCheat::GRANJA_ANIMALES:
            mundo->cuidar_animales(jugador, resultado);
            break;
        default:
            responder(jugador, TipoChat::ERROR, MSG_CHEAT_INVALIDO, resultado);
            return;
    }
    responder(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}
