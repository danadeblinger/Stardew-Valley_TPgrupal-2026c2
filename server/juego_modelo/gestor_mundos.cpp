#include "gestor_mundos.h"

GestorMundos::GestorMundos(const GestorMapas& gestor_mapas, const ConfiguracionJuego& config,
    const RegistroObjetos& registro):
    gestor_mapas(gestor_mapas) {
        for (const auto& [nombre_mapa, mapa]: gestor_mapas.get_mapas()) {
            mapas_activos.try_emplace(nombre_mapa, mapa, config, registro);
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
        std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado) {
    const auto it = jugadores.find(cambio.id_jugador);
    if (it == jugadores.end()) {
        return;
    }

    it->second.cambiar_mapa(cambio.mapa_destino, cambio.llegada);
    const MundoMapa* mundo_destino = get_mundo(cambio.mapa_destino);
    
    if (mundo_destino == nullptr) {
        return;
    }
    
    mundo_destino->presentar_a(cambio.id_jugador, cambio.llegada, resultado);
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

void GestorMundos::procesar_fin_de_dia(ResultadoAccionCliente& resultado) {
    for (auto& [nombre, mundo]: mapas_activos) {
        mundo.procesar_fin_de_dia(resultado);
    }
}