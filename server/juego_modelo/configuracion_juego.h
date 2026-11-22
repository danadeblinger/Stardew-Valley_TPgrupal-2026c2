#ifndef CONFIGURACION_JUEGO_H
#define CONFIGURACION_JUEGO_H

#include <cstdint>
#include <string>
#include <string_view>

#include <toml++/toml.hpp>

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
    float minutos_por_dia{};
    uint8_t max_jugadores{};
    ConfigJugador jugador{};
    ConfigEnemigos enemigos{};
    ConfigTrampas trampas{};
    ConfigCofres cofres{};
    ConfigCodigos codigos_info{};

    double leer_numero(const toml::table& tabla, std::string_view seccion,
                       std::string_view clave) const;
    const toml::table& leer_tabla(const toml::table& padre, std::string_view nombre) const;
    ConfigEnemigo leer_enemigo(const toml::table& tabla, std::string_view nombre) const;
    ConfigTrampa leer_trampa(const toml::table& tabla, std::string_view nombre) const;
    void leer_juego(const toml::table& config);
    void leer_jugador(const toml::table& config);
    void leer_enemigos(const toml::table& config);
    void leer_trampas_y_cofres(const toml::table& config);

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
};

#endif
