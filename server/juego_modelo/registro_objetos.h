#ifndef REGISTRO_OBJETOS_H
#define REGISTRO_OBJETOS_H

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "server/juego_modelo/herramientas/herramientas.h"  
#include "common/common_constantes.h"
#include "common/parser_toml.h"


class Herramienta;

struct InfoObjeto {
    TipoObjeto id = TipoObjeto::NINGUNO;
    std::string nombre;
    CategoriaObjeto categoria = CategoriaObjeto::HERRAMIENTA;
    bool es_colocable = false;
    bool es_regalable = true;
    uint16_t precio_compra = 0;
    uint16_t precio_venta = 0;

    // Tamaño en pixeles, informacion para los colocables
    uint16_t ancho_px = TAMANIO_TILE;
    uint16_t alto_px = TAMANIO_TILE;

};

class RegistroObjetos {
private:
    ParserToml parser;
    std::unordered_map<TipoObjeto, InfoObjeto> items;
    std::unordered_map<CategoriaObjeto, std::vector<TipoObjeto>> por_categoria;

    // Indexado por el valor del enum Calidad
    std::unordered_map<Calidad, float> multiplicadores_calidad;

    std::unordered_map<TipoObjeto, std::unique_ptr<Herramienta>> herramientas;

    std::vector<InfoObjeto> leer_grupo(const toml::table& config, const std::string& grupo,
                                       CategoriaObjeto categoria) const;
    void leer_calidades(const toml::table& config);

    std::unique_ptr<Herramienta> crear_herramienta(TipoObjeto id) const;

    std::string normalizar(const std::string& texto) const;
    std::string pasar_a_singular(const std::string& nombre) const;

public:
    RegistroObjetos();

    RegistroObjetos(const RegistroObjetos&) = delete;
    RegistroObjetos& operator=(const RegistroObjetos&) = delete;

    bool existe(TipoObjeto id) const;

    const InfoObjeto& operator[](TipoObjeto id) const;

    float get_multiplicador_calidad(Calidad calidad) const;

    const Herramienta* get_herramienta(TipoObjeto id) const;

    std::vector<const InfoObjeto*> de_categoria(CategoriaObjeto categoria) const;

    std::optional<TipoObjeto> buscar_por_nombre(const std::string& nombre) const;

    ~RegistroObjetos();
};

#endif
