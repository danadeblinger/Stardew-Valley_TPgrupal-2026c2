#include "gestor_mundos.h"

#include <algorithm>
#include <stdexcept>
#include <system_error>
#include <utility>

namespace fs = std::filesystem;

namespace {

constexpr std::size_t LARGO_MAXIMO_NOMBRE = 40;

// ancho y alto en tiles de cada mapa cuando se crea un mundo en blanco
constexpr std::array<std::pair<int, int>, CANTIDAD_MAPAS_MUNDO> TAMANIOS_EN_BLANCO = {
        std::pair{40, 40}, std::pair{22, 15}, std::pair{80, 60}, std::pair{40, 30},
        std::pair{50, 40}};

}  // namespace

GestorMundos::GestorMundos(const std::string& directorio): directorio(directorio) {}

fs::path GestorMundos::carpeta_de(const std::string& nombre) const {
    validar_nombre(nombre);
    return this->directorio / nombre;
}

void GestorMundos::validar_nombre(const std::string& nombre) {
    if (nombre.empty() || nombre.size() > LARGO_MAXIMO_NOMBRE) {
        throw std::runtime_error("El nombre del mundo tiene que tener entre 1 y " +
                                 std::to_string(LARGO_MAXIMO_NOMBRE) + " caracteres");
    }
    for (const char c: nombre) {
        const bool valido = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                            (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!valido) {
            throw std::runtime_error("El nombre solo puede tener letras, números, '_' y '-'");
        }
    }
}

std::vector<std::string> GestorMundos::listar() const {
    std::vector<std::string> nombres;
    std::error_code error;
    for (const auto& entrada: fs::directory_iterator(this->directorio, error)) {
        if (entrada.is_directory()) {
            nombres.push_back(entrada.path().filename().string());
        }
    }
    std::sort(nombres.begin(), nombres.end());
    return nombres;
}

bool GestorMundos::existe(const std::string& nombre) const {
    return fs::is_directory(carpeta_de(nombre));
}

Mundo GestorMundos::cargar(const std::string& nombre) const {
    const fs::path carpeta = carpeta_de(nombre);
    if (!fs::is_directory(carpeta)) {
        throw std::runtime_error("No existe el mundo '" + nombre + "'");
    }
    Mundo mundo;
    mundo.nombre = nombre;
    for (int i = 0; i < CANTIDAD_MAPAS_MUNDO; ++i) {
        const std::string archivo = std::string(NOMBRES_MAPAS_MUNDO[i]) + EXTENSION_MAPA;
        const fs::path ruta = carpeta / archivo;
        if (!fs::exists(ruta)) {
            throw std::runtime_error("Al mundo le falta el archivo " + archivo);
        }
        try {
            mundo.mapas[i] = this->gestor_mapa.leer(ruta.string());
        } catch (const std::exception& error) {
            throw std::runtime_error(archivo + ": " + error.what());
        }
        if (mundo.mapas[i].nombre != NOMBRES_MAPAS_MUNDO[i]) {
            throw std::runtime_error(archivo + ": el nombre del mapa tiene que ser '" +
                                     NOMBRES_MAPAS_MUNDO[i] + "'");
        }
    }
    return mundo;
}

// Se escribe primero en una carpeta temporal, asi un error no deja el mundo a medio guardar
void GestorMundos::guardar(const Mundo& mundo) const {
    const fs::path destino = carpeta_de(mundo.nombre);
    const fs::path temporal = fs::temp_directory_path() / ("editor_mundo_" + mundo.nombre);
    fs::remove_all(temporal);
    fs::create_directories(temporal);
    try {
        for (const Mapa& mapa: mundo.mapas) {
            this->gestor_mapa.guardar(mapa, temporal.string());
        }
        fs::create_directories(destino);
        for (const Mapa& mapa: mundo.mapas) {
            const std::string archivo = mapa.nombre + EXTENSION_MAPA;
            fs::copy_file(temporal / archivo, destino / archivo,
                          fs::copy_options::overwrite_existing);
        }
    } catch (...) {
        fs::remove_all(temporal);
        throw;
    }
    fs::remove_all(temporal);
}

void GestorMundos::eliminar(const std::string& nombre) const {
    const fs::path carpeta = carpeta_de(nombre);
    if (!fs::is_directory(carpeta)) {
        throw std::runtime_error("No existe el mundo '" + nombre + "'");
    }
    fs::remove_all(carpeta);
}

Mundo GestorMundos::crear_en_blanco(const std::string& nombre) {
    Mundo mundo;
    mundo.nombre = nombre;
    for (int i = 0; i < CANTIDAD_MAPAS_MUNDO; ++i) {
        Mapa& mapa = mundo.mapas[i];
        mapa.nombre = NOMBRES_MAPAS_MUNDO[i];
        mapa.tipo = TIPOS_MAPAS_MUNDO[i];
        mapa.ancho = TAMANIOS_EN_BLANCO[i].first;
        mapa.alto = TAMANIOS_EN_BLANCO[i].second;
        for (auto& capa: mapa.tiles) {
            capa.assign(mapa.alto, std::vector<int>(mapa.ancho, ID_SIN_TILE));
        }
    }
    return mundo;
}
