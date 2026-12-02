#ifndef PARSER_TOML_H
#define PARSER_TOML_H

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include <toml++/toml.hpp>

class ParserToml {
public:
    // =========Lectura de archivos==============
    toml::table parsear_archivo(const std::string& ruta) const;

    std::string leer_string(const toml::table& tabla, std::string_view clave,
                            const std::string& valor_por_defecto) const;
    std::vector<std::string> leer_strings(const toml::table& config, std::string_view clave) const;
    bool leer_bool(const toml::table& tabla, std::string_view clave, bool valor_por_defecto) const;
    float leer_float(const toml::table& tabla, std::string_view clave,
                     float valor_por_defecto) const;
    int8_t leer_int8(const toml::table& tabla, std::string_view clave,
                     int64_t valor_por_defecto) const;
    uint32_t leer_uint32(const toml::table& tabla, std::string_view clave,
                         uint32_t valor_por_defecto) const;
    uint16_t leer_uint16(const toml::table& tabla, std::string_view clave,
                         uint16_t valor_por_defecto) const;
    uint8_t leer_uint8(const toml::table& tabla, std::string_view clave,
                       uint8_t valor_por_defecto) const;
    int16_t leer_int16(const toml::table& tabla, std::string_view clave,
                       int16_t valor_por_defecto) const;
    std::vector<const toml::table*> leer_tablas(const toml::table& tabla,
                                                std::string_view clave) const;


    // =========Guardado de valores y archivos==============
    void guardar_string(toml::table& tabla, std::string_view clave, const std::string& valor) const;
    void guardar_bool(toml::table& tabla, std::string_view clave, bool valor) const;
    void guardar_float(toml::table& tabla, std::string_view clave, float valor) const;
    void guardar_int64(toml::table& tabla, std::string_view clave, int64_t valor) const;
    void guardar_tabla(toml::table& tabla, std::string_view clave, toml::table&& subtabla) const;
    void guardar_array(toml::table& tabla, std::string_view clave, toml::array&& array) const;
    void guardar_archivo(const std::string& ruta, const toml::table& tabla_principal) const;
};

#endif
