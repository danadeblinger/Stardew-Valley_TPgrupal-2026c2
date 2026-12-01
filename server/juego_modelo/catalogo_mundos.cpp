#include "catalogo_mundos.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>

#include "validador_mundo.h"

CatalogoMundos::CatalogoMundos(const std::string& directorio, uint8_t camas_minimas) {
    cargar_mundos(directorio, camas_minimas);
}

void CatalogoMundos::cargar_mundos(const std::string& directorio, uint8_t camas_minimas) {
    if (!std::filesystem::is_directory(directorio)) {
        throw std::runtime_error("No existe el directorio de mundos: " + directorio);
    }

    for (const auto& entrada: std::filesystem::directory_iterator(directorio)) {
        if (!entrada.is_directory()) {
            continue;
        }
        const std::string nombre = entrada.path().filename().string();

        try {
            // try_emplace construye el GestorMapas en el lugar; si el constructor lanza
            // (por ejemplo, un .toml mal formado) no queda nada insertado
            const auto it = mundos.try_emplace(nombre, entrada.path().string()).first;

            const std::vector<std::string> errores =
                    validar_mundo(it->second.get_mapas(), camas_minimas);
            if (!errores.empty()) {
                std::cerr << "Se omite el mundo '" << nombre << "', es invalido:\n";
                for (const std::string& error: errores) {
                    std::cerr << "  - " << error << "\n";
                }
                mundos.erase(it);
            }
        } catch (const std::exception& e) {
            std::cerr << "Se omite el mundo '" << nombre << "': " << e.what() << "\n";
        }
    }

    if (mundos.empty()) {
        throw std::runtime_error("No hay ningun mundo valido en: " + directorio);
    }
}

bool CatalogoMundos::existe(const std::string& nombre) const { return mundos.count(nombre) > 0; }

const GestorMapas& CatalogoMundos::get(const std::string& nombre) const {
    const auto it = mundos.find(nombre);
    if (it == mundos.end()) {
        throw std::invalid_argument("No existe el mundo: " + nombre);
    }
    return it->second;
}

std::vector<std::string> CatalogoMundos::nombres() const {
    std::vector<std::string> nombres;
    nombres.reserve(mundos.size());
    for (const auto& [nombre, _]: mundos) {
        nombres.push_back(nombre);
    }
    return nombres;
}

std::vector<std::string> CatalogoMundos::validar_mundo(const std::unordered_map<std::string, Mapa>& mapas,
                                                       uint8_t camas_minimas) {
    return ValidadorMundo(mapas, camas_minimas).validar();
}
