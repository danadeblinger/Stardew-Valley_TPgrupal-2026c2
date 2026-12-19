#ifndef GESTOR_MUNDOS_H
#define GESTOR_MUNDOS_H

#include <filesystem>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "gestor_archivo_mapa.h"
#include "mundo.h"

// Lee y escribe mundos en el directorio que usa el servidor (RUTA_DIRECTORIO_MUNDOS): un mundo es
// una carpeta con el nombre del mundo que tiene un .toml por cada mapa.
class GestorMundos {
private:
    GestorArchivoMapa gestor_mapa;
    std::filesystem::path directorio;

    std::filesystem::path carpeta_de(const std::string& nombre) const;

public:
    explicit GestorMundos(const std::string& directorio = RUTA_DIRECTORIO_MUNDOS);
    GestorMundos(const GestorMundos&) = delete;
    GestorMundos& operator=(const GestorMundos&) = delete;

    const std::filesystem::path& get_directorio() const { return directorio; }

    // Lanza std::runtime_error si el nombre no sirve para una carpeta de mundo
    static void validar_nombre(const std::string& nombre);

    std::vector<std::string> listar() const;
    bool existe(const std::string& nombre) const;

    // Todas lanzan std::runtime_error con un mensaje para mostrarle al usuario
    Mundo cargar(const std::string& nombre) const;
    void guardar(const Mundo& mundo) const;
    void eliminar(const std::string& nombre) const;

    // Los cinco mapas vacios, con el tamaño y el tipo que corresponde a cada uno
    static Mundo crear_en_blanco(const std::string& nombre);
};

#endif
