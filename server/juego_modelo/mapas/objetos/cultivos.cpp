#include "server/juego_modelo/mapas/objetos/cultivos.h"

#include "common/common_dtos.h"

Cultivos::Cultivos(const std::string& nombre_mapa, ObjetosMundo& objetos,
                   const RegistroObjetos& registro):
        nombre_mapa(nombre_mapa),
        objetos(objetos),
        siguiente_id(INICIO_ID_CULTIVO),
        registro(registro) {}


void Cultivos::actualizar_objeto_mundo(uint32_t id, const Cultivo& cultivo) {
    ObjetoMundo* obj = objetos.buscar(id);
    if (obj != nullptr) {
        obj->estado = cultivo.get_estado();
        obj->trabajable = cultivo.esta_listo() ? nullptr : this;
    }
}

uint32_t Cultivos::agregar(const Hitbox& zona, const Cultivo& cultivo) {
    const uint32_t id = siguiente_id++;
    const TipoObjeto fruto = cultivo.get_fruto();
    const EstadoObjeto estado = cultivo.get_estado();
    const bool listo = cultivo.esta_listo();
    cultivos.emplace(id, cultivo);

    ObjetoMundo obj{id, fruto, zona, false};
    obj.estado = estado;
    obj.clickeable = this;
    obj.trabajable = listo ? nullptr : this;
    objetos.agregar(obj);
    return id;
}

void Cultivos::cargar(const DataCultivo& data) {
    const Hitbox hitbox(Posicion(data.x, data.y), TAMANIO_TILE, TAMANIO_TILE);
    Cultivo cultivo(data.fruto, data.dias_crecimiento, data.riegos_requeridos, data.tolera_riego,
                    data.recosechable, data.dias_recosecha);
    cultivo.cargar_data(data);
    agregar(hitbox, cultivo);
}

void Cultivos::eliminar_si_cosechado(uint32_t id, ResultadoAccionCliente& resultado) {
    const auto it = cultivos.find(id);
    if (it != cultivos.end() && it->second.debe_ser_eliminado()) {
        cultivos.erase(it);
        objetos.quitar(id);
        resultado.a_mapa(nombre_mapa, ObjetoEliminadoMensaje{id});
    }
}

void Cultivos::interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) {
    const auto it = cultivos.find(id);
    if (it == cultivos.end()) {
        return;
    }
    it->second.cosechar(id, jugador, registro, resultado);
    actualizar_objeto_mundo(id, it->second);
    eliminar_si_cosechado(id, resultado);
}

bool Cultivos::trabajar(uint32_t id, TipoObjeto herramienta, Jugador& jugador,
                        ResultadoAccionCliente& resultado) {
    if (herramienta != TipoObjeto::REGADERA) {
        return false;
    }
    const auto it = cultivos.find(id);
    if (it == cultivos.end()) {
        return false;
    }
    const bool regado = it->second.regar(id, jugador, resultado);
    actualizar_objeto_mundo(id, it->second);
    return regado;
}
bool Cultivos::responde_a(uint32_t id, TipoObjeto herramienta) const {
    const auto it = cultivos.find(id);
    return herramienta == TipoObjeto::REGADERA && it != cultivos.end() && !it->second.esta_listo();
}
void Cultivos::actualizar(float dt, ResultadoAccionCliente& resultado) {
    for (auto& [id, cultivo]: cultivos) {
        cultivo.actualizar(id, dt, resultado);
    }
}

void Cultivos::al_terminar_dia() {
    for (auto& [id, cultivo]: cultivos) {
        cultivo.al_terminar_dia();
    }
}

void Cultivos::cuidar_todos(Jugador& jugador, ResultadoAccionCliente& resultado) {
    for (auto& [id, cultivo]: cultivos) {
        cultivo.cuidar(id, jugador, resultado);
        actualizar_objeto_mundo(id, cultivo);
    }
}

std::vector<DataCultivo> Cultivos::obtener_datos() const {
    std::vector<DataCultivo> datos;
    for (const auto& [id, cultivo]: cultivos) {
        const ObjetoMundo* obj = objetos.buscar(id);
        if (obj != nullptr) {
            datos.push_back(cultivo.obtener_data(obj->hitbox));
        }
    }
    return datos;
}
