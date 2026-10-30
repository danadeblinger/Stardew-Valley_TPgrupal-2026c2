#include "gestor_mapas.h"

#include <filesystem>
#include <stdexcept>
#include <utility>

#include "common/common_constantes.h"
#include "lector_mapas.h"


GestorMapas::GestorMapas(const std::string& directorio) { cargar_mapas(directorio); }

void GestorMapas::cargar_mapas(const std::string& directorio) {
    if (!std::filesystem::is_directory(directorio)) {
        throw std::runtime_error("No existe el directorio de mapas: " + directorio);
    }

    const LectorMapa lector;
    for (const auto& entrada: std::filesystem::directory_iterator(directorio)) {
        if (!entrada.is_regular_file() || entrada.path().extension() != ".toml") {
            continue;
        }
        Mapa mapa = lector.leer(entrada.path().string());
        const std::string nombre = mapa.obtener_nombre(); 
        mapas.emplace(nombre, std::move(mapa));
    }
}

const Mapa& GestorMapas::obtener_mapa(const std::string& nombre) const {
    const auto it = mapas.find(nombre);
    if (it == mapas.end()) {
        throw std::out_of_range("Mapa inexistente: " + nombre);
    }
    return it->second;
}

MapaDatosDTO GestorMapas::obtener_datos_mapa(const std::string& nombre) const {
    return obtener_mapa(nombre).get_dto();
}