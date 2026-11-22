#include "gestor_mundos.h"

GestorMundos::GestorMundos(const GestorMapas& gestor_mapas, const ConfiguracionJuego& config,
    const RegistroObjetos& registro):
    gestor_mapas(gestor_mapas), config(config), registro(registro) {
        for (const auto& [nombre_mapa, mapa]: gestor_mapas.get_mapas()) {
        if (!mapa.es_por_jugador()) {
            mapas_activos.try_emplace(nombre_mapa, mapa, nombre_mapa, config, registro);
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

void GestorMundos::aplicar_cambio_de_mapa(const CambioPortalPendiente& cambio, std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado) {
    const auto it = jugadores.find(cambio.id_jugador);
    if (it == jugadores.end()) {
        return;
    }
    
    Jugador& jugador = it->second;
    std::string clave = nombre_para(cambio.mapa_destino, jugador.get_nombre());
    const MundoMapa* mundo_destino = get_mundo(clave);
    if (mundo_destino == nullptr) {
        return;  // si no existe el mapa, se queda donde esta
    }

    jugador.cambiar_mapa(clave, cambio.llegada);
    resultado.a_jugador(cambio.id_jugador,CambioMapaMensaje{mundo_destino->get_mapa().get_dto(), cambio.llegada.get_x(), cambio.llegada.get_y()});
    
    mundo_destino->presentar_a(cambio.id_jugador, cambio.llegada, resultado);
}

void GestorMundos::procesar_fin_de_dia(ResultadoAccionCliente& resultado) {
    for (auto& [nombre, mundo]: mapas_activos) {
        mundo.procesar_fin_de_dia(resultado);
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
    for (const auto& [nombre, _] : mapas_activos) {
        nombres.push_back(nombre);
    }
    return nombres;
}

std::string GestorMundos::nombre_para(const std::string& mapa, const std::string& nombre_jugador) const {
    return gestor_mapas.obtener_mapa(mapa).es_por_jugador() ? mapa + "_" + nombre_jugador: mapa;
}

void GestorMundos::cargar_mapas_de(const std::string& duenio) {
    for (const auto& [nombre_mapa, mapa]: gestor_mapas.get_mapas()) {
        if (mapa.es_por_jugador()) {
            const std::string clave = nombre_para(nombre_mapa, duenio);
            mapas_activos.try_emplace(clave, mapa, clave, config, registro);
        }
    }
}

std::vector<AvancePelea> GestorMundos::recoger_avances_pelea() {
    std::vector<AvancePelea> todos;
    for (auto& [nombre, mundo]: mapas_activos) {
        const std::vector<AvancePelea> avances = mundo.get_avances_pelea();
        todos.insert(todos.end(), avances.begin(), avances.end());
    }
    return todos;
}

