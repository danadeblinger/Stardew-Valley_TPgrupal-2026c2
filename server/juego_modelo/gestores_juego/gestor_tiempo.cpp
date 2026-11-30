#include "server/juego_modelo/gestores_juego/gestor_tiempo.h"

#include <algorithm>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

GestorTiempo::GestorTiempo(uint16_t minutos_por_dia):
        reloj(minutos_por_dia) {}

void GestorTiempo::establecer_dia(uint32_t dia) { reloj.establecer_dia(dia); }

bool GestorTiempo::esta_detenido() const { return reloj.esta_detenido(); }

uint32_t GestorTiempo::get_dia() const { return reloj.get_dia(); }

uint8_t GestorTiempo::get_hora() const { return reloj.get_hora(); }

uint8_t GestorTiempo::get_minuto() const { return reloj.get_minuto(); }

bool GestorTiempo::todos_terminaron_el_dia(
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    if (jugadores.empty()) {
        return false;
    }
    return std::all_of(jugadores.begin(), jugadores.end(), [](const auto& entrada) {
        return entrada.second.esta_inconsciente() || entrada.second.esta_durmiendo();
    });
}

bool GestorTiempo::todos_inconscientes(
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return !jugadores.empty() &&
           std::all_of(jugadores.begin(), jugadores.end(), [](const auto& entrada) {
               return entrada.second.esta_inconsciente();
           });
}

bool GestorTiempo::todos_confirmaron(
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return !jugadores.empty() && confirmaron_fin_dia.size() == jugadores.size();
}

bool GestorTiempo::actualizar(float delta_time) {
    if (reloj.esta_detenido()) {
        return false;
    }
    reloj.actualizar(delta_time);
    return !reloj.esta_detenido();
}

void GestorTiempo::verificar_fin_dia(const std::unordered_map<uint32_t, Jugador>& jugadores,
                                     ResultadoAccionCliente& resultado) {
    const bool termino_por_tiempo = reloj.esta_detenido();
    if (!termino_por_tiempo && !todos_terminaron_el_dia(jugadores)) {
        return;
    }
    reloj.detener();

    const char* motivo = MSG_FIN_DIA_TIEMPO;
    if (!termino_por_tiempo) {
        motivo = todos_inconscientes(jugadores) ? MSG_FIN_DIA_INCONSCIENTES
                                                : MSG_FIN_DIA_TODOS_DESCANSAN;
    }

    resultado.a_todos(FinDiaMensaje{motivo});
}

bool GestorTiempo::confirmar_fin_dia(uint32_t id_jugador,
                                     const std::unordered_map<uint32_t, Jugador>& jugadores) {
    // Solo tiene sentido si el dia termino y el jugador esta conectado
    if (!reloj.esta_detenido() || jugadores.find(id_jugador) == jugadores.end()) {
        return false;
    }
    confirmaron_fin_dia.insert(id_jugador);
    if (todos_confirmaron(jugadores)) {
        empezar_nuevo_dia();
        return true;
    }
    return false;
}

bool GestorTiempo::al_desconectar_jugador(uint32_t id_jugador,
                                          const std::unordered_map<uint32_t, Jugador>& jugadores) {
    confirmaron_fin_dia.erase(id_jugador);
    // Si el dia estaba terminado y ya no queda nadie sin confirmar, el dia sigue
    // Y si se fue el ultimo, arranca un dia nuevo para no dejar el mundo congelado
    if (reloj.esta_detenido() && (jugadores.empty() || todos_confirmaron(jugadores))) {
        empezar_nuevo_dia();
        return true;
    }
    return false;
}
void GestorTiempo::empezar_nuevo_dia() {
    confirmaron_fin_dia.clear();
    reloj.empezar_nuevo_dia();
}


// Solo se duerme de dia, con vida y dentro de la cabaña (el server no confia en el cliente)
void GestorTiempo::dormir(Jugador& jugador, bool en_interior_cabana,
                          ResultadoAccionCliente& resultado) {
    if (jugador.esta_inconsciente() || reloj.esta_detenido() || !en_interior_cabana) {
        return;
    }

    jugador.dormir();
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::SISTEMA, EMISOR_CABANA, MSG_DORMIR_ACOSTADO});
}

