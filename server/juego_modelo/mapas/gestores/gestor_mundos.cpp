#include "gestor_mundos.h"

#include <vector>

GestorMundos::GestorMundos(const GestorMapas& gestor_mapas, const ConfiguracionJuego& config,
                           const RegistroObjetos& registro,
                           const std::vector<DataMapa>& data_mapa) {
    for (const auto& [nombre_mapa, mapa]: gestor_mapas.get_mapas()) {
        mapas_activos.try_emplace(nombre_mapa, mapa, nombre_mapa, config, registro);
    }

    for (const DataMapa& datos: data_mapa) {
        MundoMapa* mundo = get_mundo(datos.nombre);
        if (mundo != nullptr) {
            mundo->cargar_datos(datos);
        }
    }
}


void GestorMundos::actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                              ResultadoAccionCliente& resultado) {
    for (auto& [nombre, mapa]: mapas_activos) {

        mapa.actualizar(delta_time, jugadores, resultado);

        for (const CambioPortalPendiente& cambio: mapa.get_cambios_mapa()) {
            aplicar_cambio_de_mapa(cambio, jugadores, resultado);
        }
    }
}

void GestorMundos::aplicar_cambio_de_mapa(const CambioPortalPendiente& cambio,
                                          std::unordered_map<uint32_t, Jugador>& jugadores,
                                          ResultadoAccionCliente& resultado) {
    const auto it = jugadores.find(cambio.id_jugador);
    if (it == jugadores.end()) {
        return;
    }

    Jugador& jugador = it->second;
    const MundoMapa* mundo_destino = get_mundo(cambio.mapa_destino);
    if (mundo_destino == nullptr) {
        return;  // si no existe el mapa, se queda donde esta
    }

    jugador.cambiar_mapa(cambio.mapa_destino, cambio.llegada);
    resultado.a_jugador(cambio.id_jugador,
                        CambioMapaMensaje{mundo_destino->get_mapa().get_dto(),
                                          cambio.llegada.get_x(), cambio.llegada.get_y()});

    mundo_destino->presentar_a(cambio.id_jugador, cambio.llegada, resultado);
}

void GestorMundos::procesar_fin_de_dia() {
    for (auto& [nombre, mundo]: mapas_activos) {
        mundo.procesar_fin_de_dia();
    }
}


MundoMapa* GestorMundos::get_mundo(const std::string& nombre_mapa) {
    auto it = mapas_activos.find(nombre_mapa);
    if (it != mapas_activos.end()) {
        return &it->second;
    }
    return nullptr;
}

const MundoMapa* GestorMundos::get_mundo(const std::string& nombre_mapa) const {
    auto it = mapas_activos.find(nombre_mapa);
    if (it != mapas_activos.end()) {
        return &it->second;
    }
    return nullptr;
}

std::vector<std::string> GestorMundos::nombres_mapas() const {
    std::vector<std::string> nombres;
    nombres.reserve(mapas_activos.size());
    for (const auto& [nombre, _]: mapas_activos) {
        nombres.push_back(nombre);
    }
    return nombres;
}


std::vector<DataMapa> GestorMundos::obtener_datos_mapas() const {
    std::vector<DataMapa> datos;
    for (const auto& [nombre, mundo]: mapas_activos) {
        if (mundo.get_mapa().es_persistente()) {
            datos.push_back(mundo.obtener_datos());
        }
    }
    return datos;
}

Posicion GestorMundos::asignar_cama_a_jugador(const std::string& nombre_duenio,
                                              ResultadoAccionCliente& resultado) {
    MundoMapa* mundo = get_mundo(NOMBRE_MAPA_DESPERTAR);
    if (mundo == nullptr) {
        throw std::runtime_error("No existe el mapa de la cabaña");
    }
    return mundo->asignar_cama_a(nombre_duenio, resultado);
}

const ObjetoMundo* GestorMundos::objeto_al_alcance(Jugador& jugador) const {
    const std::optional<uint32_t> id_obj = jugador.get_npc_actual();
    const MundoMapa* mundo = get_mundo(jugador.get_mapa());
    const ObjetoMundo* obj = (id_obj && mundo) ? mundo->buscar_objeto(*id_obj) : nullptr;
    if (obj == nullptr || !jugador.esta_al_alcance(obj->hitbox)) {
        jugador.dejar_de_hablar();
        return nullptr;
    }
    return obj;
}
std::vector<AvancePelea> GestorMundos::recoger_avances_pelea() {
    std::vector<AvancePelea> todos;
    for (auto& [nombre, mundo]: mapas_activos) {
        const std::vector<AvancePelea> avances = mundo.get_avances_pelea();
        todos.insert(todos.end(), avances.begin(), avances.end());
    }
    return todos;
}
