#ifndef REGISTRO_OBJETOS_H
#define REGISTRO_OBJETOS_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include <toml++/toml.hpp>

#include "common/common_constantes.h"

enum class CategoriaObjeto : uint8_t {
    HERRAMIENTA,
    MINERAL,
    PRODUCTO_GRANJA,
    SEMILLA,
    DECORATIVO,
    MUEBLE
};

struct InfoObjeto {
    TipoObjeto id = TipoObjeto::NINGUNO;
    std::string nombre;
    CategoriaObjeto categoria = CategoriaObjeto::HERRAMIENTA;
    bool es_colocable = false;
    bool es_regalable = true;
    uint16_t precio_compra = 0;
    uint16_t precio_venta = 0;

    // Tamaño en tiles, solo importa si es colocable
    uint8_t ancho = 1;
    uint8_t alto = 1;
};

class RegistroObjetos {
private:
    std::unordered_map<TipoObjeto, InfoObjeto> items;
    std::unordered_map<CategoriaObjeto, std::vector<TipoObjeto>> por_categoria;

    // Indexado por el valor del enum Calidad
    std::unordered_map<Calidad, float> multiplicadores_calidad;

    std::vector<InfoObjeto> leer_grupo(const toml::table& config, const std::string& grupo,
                                       CategoriaObjeto categoria) const;

    void leer_calidades(const toml::table& config);

public:
    RegistroObjetos();

    RegistroObjetos(const RegistroObjetos&) = delete;
    RegistroObjetos& operator=(const RegistroObjetos&) = delete;

    bool existe(TipoObjeto id) const;

    const InfoObjeto& operator[](TipoObjeto id) const;

    float get_multiplicador_calidad(Calidad calidad) const;
    // Para los catalogos de los NPCs
    std::vector<const InfoObjeto*> de_categoria(CategoriaObjeto categoria) const;

    ~RegistroObjetos();
};

#endif
