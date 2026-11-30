#include "gestor_mapas.h"

#include <filesystem>
#include <stdexcept>
#include <utility>

#include "common/common_constantes.h"

#include "server/juego_modelo/mapas/estructura/lector_mapa.h"


GestorMapas::GestorMapas(const std::string& directorio) {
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

const std::unordered_map<std::string, Mapa>& GestorMapas::get_mapas() const { return mapas; }
