#ifndef CONFIGURACION_JUEGO_H
#define CONFIGURACION_JUEGO_H

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>

#include <toml++/toml.hpp>

#include "common/common_constantes.h"
#include "common/parser_toml.h"

struct ConfigJugador {
    uint16_t vida_inicial;
    uint16_t energia_inicial;
    uint16_t danio_espada;
    float velocidad;
};
struct ConfigEnemigo {
    uint16_t vida;
    uint16_t danio;
    float velocidad;
    float rango_vision;
    float rango_ataque;
    float cooldown;
};

struct ConfigCultivo {
    TipoObjeto fruto = TipoObjeto::NINGUNO;
    uint8_t dias_crecimiento = 0;
    uint8_t riegos_requeridos = 0;
    bool tolera_riego = false;
    bool recosechable = false;
    uint8_t dias_recosecha = 0;
};

struct ConfigAnimal {
    float velocidad = 0.0F;
    uint8_t dias_produccion = 0;
    uint8_t max_por_granja = 0;
};

struct ConfigAnimales {
    ConfigAnimal vaca;
    ConfigAnimal gallina;
};

struct ConfigMineral {
    TipoObjeto recurso;
    TipoObjeto tipo_roca;
    uint8_t golpes_totales;
};
struct ConfigCalavera {
    uint16_t vida;
    uint16_t danio_llama;  // el de la llama azul
    float velocidad_llama;
    float rango_vision;
    float cooldown;
};
struct ConfigEnemigos {
    ConfigEnemigo esqueleto;
    ConfigEnemigo orco;
    ConfigEnemigo vampiro;
    ConfigEnemigo vampira;
    ConfigCalavera calavera;
};
struct ConfigTrampa {
    uint16_t danio;
    float segundos_inactiva;
    float segundos_activa;
};
struct ConfigTrampas {
    ConfigTrampa pinches;
    ConfigTrampa lanzallamas;
};
struct ConfigCofres {
    uint32_t oro_minimo;
    uint32_t oro_maximo;
};

struct ConfigCodigos {
    uint32_t codigo_min;
    uint32_t codigo_max;
};

// Lee configuracion_juego.toml una vez al arrancar el server
class ConfiguracionJuego {
private:
    ParserToml parser;
    float minutos_por_dia{};
    uint8_t max_jugadores{};
    ConfigJugador jugador{};
    ConfigEnemigos enemigos{};
    ConfigTrampas trampas{};
    ConfigCofres cofres{};
    ConfigCodigos codigos_info{};
    ConfigAnimales animales{};
    std::unordered_map<TipoObjeto, ConfigCultivo> cultivos;
    std::unordered_map<TipoObjeto, ConfigMineral> minerales;

    const toml::table& leer_tabla(const toml::table& padre, std::string_view nombre) const;
    ConfigEnemigo leer_enemigo(const toml::table& tabla) const;
    ConfigTrampa leer_trampa(const toml::table& tabla) const;
    ConfigCultivo leer_cultivo(const toml::table& tabla, TipoObjeto fruto) const;
    ConfigAnimal leer_animal(const toml::table& tabla) const;

    void leer_juego(const toml::table& config);
    void leer_jugador(const toml::table& config);
    void leer_enemigos(const toml::table& config);
    void leer_trampas_y_cofres(const toml::table& config);
    void leer_cultivos_y_animales(const toml::table& config);
    ConfigMineral leer_mineral(const toml::table& tabla, TipoObjeto recurso,
                               TipoObjeto tipo_roca) const;
    void leer_minerales(const toml::table& config);

public:
    explicit ConfiguracionJuego(const std::string& ruta);
    ConfiguracionJuego(const ConfiguracionJuego&) = delete;
    ConfiguracionJuego& operator=(const ConfiguracionJuego&) = delete;

    float get_minutos_por_dia() const;
    uint8_t get_max_jugadores() const;
    const ConfigJugador& get_jugador() const;
    const ConfigEnemigos& get_enemigos() const;
    const ConfigTrampas& get_trampas() const;
    const ConfigCofres& get_cofres() const;
    const ConfigCodigos& get_codigos_info() const;
    const ConfigAnimales& get_animales() const;
    const ConfigCultivo* get_cultivo(TipoObjeto semilla) const;
    const ConfigMineral* get_mineral(TipoObjeto recurso) const;
};

#endif
