#include "gestor_mapas.h"

#include <filesystem>
#include <stdexcept>
#include <utility>

#include "common/common_constantes.h"

#include "lector_mapa.h"


GestorMapas::GestorMapas(const std::string& directorio, const CatalogoTiles& catalogo):
        mapas(), catalogo(catalogo) {
    cargar_mapas(directorio);
}

void GestorMapas::cargar_mapas(const std::string& directorio) {
    std::filesystem::path ruta_caverna = std::filesystem::path(directorio) / "caverna.toml";

    if (!std::filesystem::exists(ruta_caverna)) {
        throw std::runtime_error("No se encontró el archivo de la caverna en: " +
                                 ruta_caverna.string());
    }

    const LectorMapa lector(catalogo);
    Mapa mapa = lector.leer(ruta_caverna.string());

    const std::string nombre = mapa.obtener_nombre();
    mapas.emplace(nombre, std::move(mapa));
}


const Mapa& GestorMapas::obtener_mapa(const std::string& nombre) const {
    const auto it = mapas.find(nombre);
    if (it == mapas.end()) {
        throw std::out_of_range("Mapa inexistente: " + nombre);
    }
    return it->second;
}

const std::unordered_map<std::string, Mapa>& GestorMapas::get_mapas() const { return mapas; }
