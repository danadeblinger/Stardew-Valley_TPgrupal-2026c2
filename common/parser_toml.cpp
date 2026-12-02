#include "parser_toml.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <utility>
#include <vector>

toml::table ParserToml::parsear_archivo(const std::string& ruta) const {
    return toml::parse_file(ruta);
}

std::string ParserToml::leer_string(const toml::table& tabla, std::string_view clave,
                                    const std::string& valor_por_defecto) const {
    return tabla[clave].value_or(valor_por_defecto);
}

std::vector<std::string> ParserToml::leer_strings(const toml::table& config,
                                                  std::string_view clave) const {
    std::vector<std::string> resultado;
    const toml::array* array = config[clave].as_array();
    if (array == nullptr) {
        return resultado;
    }

    for (const toml::node& nodo: *array) {
        if (const auto val = nodo.value<std::string>()) {
            resultado.push_back(*val);
        }
    }
    return resultado;
}

bool ParserToml::leer_bool(const toml::table& tabla, std::string_view clave,
                           bool valor_por_defecto) const {
    return tabla[clave].value_or(valor_por_defecto);
}

float ParserToml::leer_float(const toml::table& tabla, std::string_view clave,
                             float valor_por_defecto) const {
    if (const auto val = tabla[clave].value<double>()) {
        return static_cast<float>(*val);
    }
    if (const auto val = tabla[clave].value<std::int64_t>()) {
        return static_cast<float>(*val);
    }
    return valor_por_defecto;
}

int8_t ParserToml::leer_int8(const toml::table& tabla, std::string_view clave,
                             int64_t valor_por_defecto) const {
    return static_cast<int8_t>(tabla[clave].value_or(valor_por_defecto));
}

int16_t ParserToml::leer_int16(const toml::table& tabla, std::string_view clave,
                               int16_t valor_por_defecto) const {
    return static_cast<int16_t>(tabla[clave].value_or(static_cast<int64_t>(valor_por_defecto)));
}

uint32_t ParserToml::leer_uint32(const toml::table& tabla, std::string_view clave,
                                 uint32_t valor_por_defecto) const {
    return static_cast<uint32_t>(
            tabla[clave].value_or(static_cast<std::int64_t>(valor_por_defecto)));
}

uint16_t ParserToml::leer_uint16(const toml::table& tabla, std::string_view clave,
                                 std::uint16_t valor_por_defecto) const {
    return static_cast<uint16_t>(tabla[clave].value_or(static_cast<int64_t>(valor_por_defecto)));
}

uint8_t ParserToml::leer_uint8(const toml::table& tabla, std::string_view clave,
                               uint8_t valor_por_defecto) const {
    return static_cast<uint8_t>(tabla[clave].value_or(static_cast<int64_t>(valor_por_defecto)));
}


std::vector<const toml::table*> ParserToml::leer_tablas(const toml::table& config,
                                                        std::string_view clave) const {
    std::vector<const toml::table*> tablas;
    const toml::array* lista = config[clave].as_array();
    if (lista == nullptr) {
        return tablas;
    }

    for (const toml::node& nodo: *lista) {
        const toml::table* tabla = nodo.as_table();
        if (tabla != nullptr) {
            tablas.push_back(tabla);
        }
    }
    return tablas;
}


void ParserToml::guardar_string(toml::table& tabla, std::string_view clave,
                                const std::string& valor) const {
    tabla.insert_or_assign(clave, valor);
}

void ParserToml::guardar_bool(toml::table& tabla, std::string_view clave, bool valor) const {
    tabla.insert_or_assign(clave, valor);
}

void ParserToml::guardar_float(toml::table& tabla, std::string_view clave, float valor) const {
    tabla.insert_or_assign(clave, static_cast<double>(valor));
}

void ParserToml::guardar_int64(toml::table& tabla, std::string_view clave, int64_t valor) const {
    tabla.insert_or_assign(clave, valor);
}

void ParserToml::guardar_tabla(toml::table& tabla, std::string_view clave,
                               toml::table&& subtabla) const {
    tabla.insert_or_assign(clave, std::move(subtabla));
}

void ParserToml::guardar_array(toml::table& tabla, std::string_view clave,
                               toml::array&& array) const {
    tabla.insert_or_assign(clave, std::move(array));
}
void ParserToml::guardar_archivo(const std::string& ruta, const toml::table& tabla) const {
    const std::filesystem::path ruta_fs(ruta);
    if (ruta_fs.has_parent_path()) {
        std::filesystem::create_directories(ruta_fs.parent_path());
    }
    // Se escribe primero en un archivo temporal y luego se reemplaza el original
    // para que el archivo de la partida guardada no quede a medias si se cierra el server
    // abruptamente.
    const std::filesystem::path ruta_temporal = ruta + ".tmp";
    std::ofstream archivo(ruta_temporal);
    if (!archivo.is_open()) {
        throw std::runtime_error("Error del servidor: No se pudo abrir el archivo para escribir " +
                                 ruta_temporal.string());
    }
    archivo << tabla;
    archivo.close();

    std::filesystem::rename(ruta_temporal, ruta_fs);
}
