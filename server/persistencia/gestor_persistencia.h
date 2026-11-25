#ifndef GESTOR_PERSISTENCIA_H
#define GESTOR_PERSISTENCIA_H

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

#include <toml++/toml.hpp>

#include "common/common_mensajes.h"
#include "common/common_dtos.h"
#include "common/parser_toml.h"
#include "datos_persistencia.h"

class GestorPersistencia {
private:
    std::filesystem::path directorio;
    ParserToml parser;

    std::filesystem::path ruta_de(const std::string& nombre_partida) const;

    toml::array guardar_inventario(const InventarioDTO& inventario) const;
    InventarioDTO leer_inventario(const toml::table& tabla) const;

    toml::table guardar_jugador(const DataJugador& jugador) const;
    DataJugador leer_jugador(const toml::table& tabla) const;

    toml::table guardar_tile_modificado(const DataTileModificado& tile) const;
    DataTileModificado leer_tile_modificado(const toml::table& tabla) const;

    toml::table guardar_item_suelo(const DataItemSuelo& item) const;
    DataItemSuelo leer_item_suelo(const toml::table& tabla) const;

    toml::table guardar_cultivo(const DataCultivo& cultivo) const;
    DataCultivo leer_cultivo(const toml::table& tabla) const;

    toml::table guardar_animal(const DataAnimal& animal) const;
    DataAnimal leer_animal(const toml::table& tabla) const;

    toml::table guardar_cofre(const DataCofre& cofre) const;
    DataCofre leer_cofre(const toml::table& tabla) const;

    toml::table guardar_mapa(const DataMapa& mapa) const;
    DataMapa leer_mapa(const toml::table& tabla) const;

    toml::array guardar_sets_comunitarios(const std::vector<DataSetComunitario>& sets) const;
    std::vector<DataSetComunitario> leer_sets_comunitarios(const toml::table& tabla) const;

    toml::table guardar_cama(const DataCama& cama) const;
    DataCama leer_cama(const toml::table& tabla) const;

    toml::table guardar_decoracion(const DataDecoracion& decoracion) const;
    DataDecoracion leer_decoracion(const toml::table& tabla) const;

    std::optional<InfoPartida> leer_info_de(const std::string& nombre_partida, const std::string& nombre_personaje) const;


public:
    explicit GestorPersistencia(std::string directorio);

   
    bool existe_partida(const std::string& nombre_partida) const;
    void guardar_partida(const std::string& nombre_partida, const DataPartida& datos) const;
    std::optional<DataPartida> cargar_partida(const std::string& nombre_partida) const;

    std::vector<InfoPartida> listar_partidas_de(const std::string& nombre_personaje) const;

    std::optional<std::string> buscar_partida_por_codigo(uint32_t codigo) const;

    GestorPersistencia(const GestorPersistencia&) = delete;
    GestorPersistencia& operator=(const GestorPersistencia&) = delete;

};

#endif