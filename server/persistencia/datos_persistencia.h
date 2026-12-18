#ifndef DATOS_PERSISTENCIA_H
#define DATOS_PERSISTENCIA_H

#include <algorithm>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"


struct DataJugador {
    std::string nombre;
    std::string mapa;
    float x = 0;
    float y = 0;
    uint32_t oro = 0;
    uint16_t vida = 0;
    uint16_t energia = 0;
    InventarioDTO inventario{};
    EstiloPelo estilo_pelo = EstiloPelo::LONG;
    ColorRopa ropa{};
};


struct DataTileModificado {
    uint16_t x_tile = 0;
    uint16_t y_tile = 0;
    uint32_t id_suelo = 0;
    bool plantable = false;
};


struct DataItemSuelo {
    TipoObjeto tipo = TipoObjeto::NINGUNO;
    uint8_t cantidad = 0;
    float x = 0;
    float y = 0;
};

struct DataCultivo {
    float x = 0.;
    float y = 0;
    TipoObjeto fruto = TipoObjeto::NINGUNO;
    uint8_t dias_crecimiento = 0;
    uint8_t dias_actuales = 0;
    uint8_t riegos_requeridos = 0;
    uint8_t riegos_hoy = 0;
    bool tolera_riego = false;
    bool recosechable = false;
    uint8_t dias_recosecha = 0;
    bool salto_riego_ayer = false;
    uint8_t dias_retraso_riego = 0;
    uint8_t dias_listo_sin_cosechar = 0;
    float tiempo_sin_regar = 0;
    float tiempo_listo_sin_cosechar = 0;
};

struct DataAnimal {
    float x;
    float y;
    TipoObjeto tipo;
    uint8_t dias_sin_producir = 0;
    bool producto_listo = false;
    bool aviso_pendiente = false;
};

struct DataCofre {
    float x = 0;
    float y = 0;
    std::string duenio;
    InventarioDTO inventario{};
};

struct DataSetComunitario {
    IdSet id;
    std::vector<uint32_t> progresos;
};

struct DataCama {
    std::string duenio;
    float x;
    float y;
    float ancho;
    float alto;
    float despertar_x;
    float despertar_y;
};
struct DataDecoracion {
    TipoObjeto tipo;
    float x;
    float y;
};

struct DataMapa {
    std::string nombre;
    std::vector<DataTileModificado> tiles_modificados;
    std::vector<DataItemSuelo> items_suelo;
    std::vector<DataCultivo> cultivos;
    std::vector<DataAnimal> animales;
    std::vector<DataCofre> cofres;
    std::vector<DataCama> camas;
    std::vector<DataDecoracion> decoraciones;
};

struct DataPartida {
    uint32_t id;
    std::string nombre;
    std::string duenio;
    std::string mundo;
    uint32_t dia_actual = 1;
    uint8_t max_jugadores = 4;
    std::optional<uint32_t> codigo = std::nullopt;
    std::vector<DataJugador> jugadores;
    std::vector<DataSetComunitario> sets_comunitarios;
    std::vector<DataMapa> mapas;

    const DataJugador* buscar_jugador(const std::string& nombre) const {
        const auto it =
                std::find_if(jugadores.begin(), jugadores.end(),
                             [&](const DataJugador& jugador) { return jugador.nombre == nombre; });
        return it != jugadores.end() ? &(*it) : nullptr;
    }
};

#endif
