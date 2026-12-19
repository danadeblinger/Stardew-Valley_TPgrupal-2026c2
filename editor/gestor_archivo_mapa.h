#ifndef GESTOR_ARCHIVO_MAPA_H
#define GESTOR_ARCHIVO_MAPA_H

#include <span>
#include <string>

#include "common/parser_toml.h"

#include "definiciones_de_mapa.h"

class GestorArchivoMapa {
private:
    ParserToml parser;

    // Validaciones de formato
    static void validar_nombre(const std::string& nombre);
    static void validar_tipo(int tipo);
    static void validar_tamanio(int ancho, int alto);

    static void validar_en_lista(const std::string& valor, std::span<const char* const> permitidos,
                                 const std::string& que);
    static void validar_en_mapa(int x, int y, const Mapa& mapa, const std::string& que);
    static void validar_elementos(const Mapa& mapa);

    Mapa cargar_desde(const std::string& ruta_archivo) const;
    void leer_capas(Mapa& mapa, const toml::table& raiz) const;
    void leer_elementos(Mapa& mapa, const toml::table& raiz) const;

    toml::table armar_tabla(const Mapa& mapa) const;
    toml::array armar_capa(const Mapa& mapa, Capa capa) const;
    void guardar_elementos(const Mapa& mapa, toml::table& raiz) const;

public:
    GestorArchivoMapa() = default;
    GestorArchivoMapa(const GestorArchivoMapa&) = delete;
    GestorArchivoMapa& operator=(const GestorArchivoMapa&) = delete;

    std::optional<Mapa> cargar(const std::string& ruta_archivo) const;
    // Igual que cargar, pero si el archivo no sirve lanza una excepcion que dice por que
    Mapa leer(const std::string& ruta_archivo) const { return cargar_desde(ruta_archivo); }

    std::string guardar(const Mapa& mapa, const std::string& carpeta) const;
};

#endif
