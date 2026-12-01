#include "gestor_mapas.h"

#include <filesystem>
#include <stdexcept>
#include <utility>

#include "common/common_constantes.h"

#include "server/juego_modelo/mapas/estructura/lector_mapa.h"


GestorMapas::GestorMapas(const std::string& directorio) {
    // "mundos/valle/" tiene filename vacio; nos quedamos con "valle"
    std::filesystem::path ruta(directorio);
    if (!ruta.has_filename()) {
        ruta = ruta.parent_path();
    }
    nombre_mundo = ruta.filename().string();
    cargar_mapas(directorio);
}

void GestorMapas::cargar_mapas(const std::string& directorio) {
    CatalogoTiles catalogo;
    LectorMapa lector(catalogo);

    for (const auto& entrada: std::filesystem::directory_iterator(directorio)) {
        if (entrada.path().extension() != ".toml") {
            continue;
        }
        Mapa mapa = lector.leer(entrada.path().string());
        const std::string nombre = mapa.get_nombre();
        mapas.emplace(nombre, std::move(mapa));
    }

}

const std::string& GestorMapas::get_nombre_mundo() const { return nombre_mundo; }

const std::unordered_map<std::string, Mapa>& GestorMapas::get_mapas() const { return mapas; }
