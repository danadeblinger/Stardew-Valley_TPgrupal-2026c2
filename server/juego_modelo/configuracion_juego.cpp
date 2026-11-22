#include "configuracion_juego.h"

#include <optional>
#include <stdexcept>

ConfiguracionJuego::ConfiguracionJuego(const std::string& ruta) {
    const toml::table config = toml::parse_file(ruta);
    leer_juego(config);
    leer_jugador(config);
    leer_enemigos(config);
    leer_trampas_y_cofres(config);
}

double ConfiguracionJuego::leer_numero(const toml::table& tabla, std::string_view seccion,
                                       std::string_view clave) const {

    const std::optional<double> valor = tabla[clave].value<double>();

    if (!valor || *valor < 0) {
        throw std::runtime_error("Configuracion invalida: falta o es negativo '" +
                                 std::string(clave) + "' en [" + std::string(seccion) + "]");
    }

    return *valor;
}

const toml::table& ConfiguracionJuego::leer_tabla(const toml::table& padre,
                                                  std::string_view nombre) const {

    const toml::table* tabla = padre[nombre].as_table();

    if (tabla == nullptr) {
        throw std::runtime_error("Configuracion invalida: falta la seccion [" +
                                 std::string(nombre) + "]");
    }

    return *tabla;
}

ConfigEnemigo ConfiguracionJuego::leer_enemigo(const toml::table& tabla,
                                               std::string_view nombre) const {
    ConfigEnemigo cfg;
    cfg.vida = static_cast<uint16_t>(leer_numero(tabla, nombre, "vida"));
    cfg.danio = static_cast<uint16_t>(leer_numero(tabla, nombre, "danio"));
    cfg.velocidad = static_cast<float>(leer_numero(tabla, nombre, "velocidad"));
    cfg.rango_vision = static_cast<float>(leer_numero(tabla, nombre, "rango_vision"));
    cfg.rango_ataque = static_cast<float>(leer_numero(tabla, nombre, "rango_ataque"));
    cfg.cooldown = static_cast<float>(leer_numero(tabla, nombre, "cooldown"));
    return cfg;
}

ConfigTrampa ConfiguracionJuego::leer_trampa(const toml::table& tabla,
                                             std::string_view nombre) const {
    ConfigTrampa cfg;
    cfg.danio = static_cast<uint16_t>(leer_numero(tabla, nombre, "danio"));
    cfg.segundos_inactiva = static_cast<float>(leer_numero(tabla, nombre, "segundos_inactiva"));
    cfg.segundos_activa = static_cast<float>(leer_numero(tabla, nombre, "segundos_activa"));
    return cfg;
}

void ConfiguracionJuego::leer_juego(const toml::table& config) {
    const toml::table& juego = leer_tabla(config, "juego");
    const std::optional<std::string> velocidad = juego["velocidad_dia"].value<std::string>();

    if (!velocidad) {
        throw std::runtime_error("Configuracion invalida: falta 'velocidad_dia' en [juego]");
    }

    minutos_por_dia = static_cast<float>(
            leer_numero(leer_tabla(config, "velocidad_dia"), "velocidad_dia", *velocidad));

    max_jugadores = static_cast<uint8_t>(leer_numero(juego, "juego", "max_jugadores"));

    if (minutos_por_dia <= 0 || max_jugadores == 0) {
        throw std::runtime_error(
                "Configuracion invalida: minutos por dia y jugadores deben ser > 0");
    }

    codigos_info.codigo_min = static_cast<uint32_t>(leer_numero(juego, "juego", "codigo_min"));
    codigos_info.codigo_max = static_cast<uint32_t>(leer_numero(juego, "juego", "codigo_max"));
    if (codigos_info.codigo_min == 0 || codigos_info.codigo_min > codigos_info.codigo_max) {
        throw std::runtime_error("Configuracion invalida: codigo_min debe ser mayor 0 y menor a codigo_max");
    }
}

void ConfiguracionJuego::leer_jugador(const toml::table& config) {
    const toml::table& tabla = leer_tabla(config, "jugador");
    jugador.vida_inicial = static_cast<uint16_t>(leer_numero(tabla, "jugador", "vida_inicial"));
    jugador.energia_inicial =
            static_cast<uint16_t>(leer_numero(tabla, "jugador", "energia_inicial"));
    jugador.danio_espada = static_cast<uint16_t>(leer_numero(tabla, "jugador", "danio_espada"));
    jugador.velocidad = static_cast<float>(leer_numero(tabla, "jugador", "velocidad"));
    // El cliente divide por estos valores para dibujar las barras
    if (jugador.vida_inicial == 0 || jugador.energia_inicial == 0) {
        throw std::runtime_error("Configuracion invalida: vida y energia iniciales deben ser > 0");
    }
}

void ConfiguracionJuego::leer_enemigos(const toml::table& config) {
    const toml::table& tabla = leer_tabla(config, "enemigos");
    enemigos.esqueleto = leer_enemigo(leer_tabla(tabla, "esqueleto"), "enemigos.esqueleto");
    enemigos.orco = leer_enemigo(leer_tabla(tabla, "orco"), "enemigos.orco");
    enemigos.vampiro = leer_enemigo(leer_tabla(tabla, "vampiro"), "enemigos.vampiro");
    enemigos.vampira = leer_enemigo(leer_tabla(tabla, "vampira"), "enemigos.vampira");

    const toml::table& calavera = leer_tabla(tabla, "calavera");
    enemigos.calavera.vida = static_cast<uint16_t>(leer_numero(calavera, "calavera", "vida"));
    enemigos.calavera.danio_llama =
            static_cast<uint16_t>(leer_numero(calavera, "calavera", "danio_llama"));
    enemigos.calavera.velocidad_llama =
            static_cast<float>(leer_numero(calavera, "calavera", "velocidad_llama"));
    enemigos.calavera.rango_vision =
            static_cast<float>(leer_numero(calavera, "calavera", "rango_vision"));
    enemigos.calavera.cooldown = static_cast<float>(leer_numero(calavera, "calavera", "cooldown"));
}

void ConfiguracionJuego::leer_trampas_y_cofres(const toml::table& config) {
    const toml::table& tabla = leer_tabla(config, "trampas");
    trampas.pinches = leer_trampa(leer_tabla(tabla, "pinches"), "trampas.pinches");
    trampas.lanzallamas = leer_trampa(leer_tabla(tabla, "lanzallamas"), "trampas.lanzallamas");

    const toml::table& tabla_cofres = leer_tabla(config, "cofres_mazmorra");
    cofres.oro_minimo =
            static_cast<uint32_t>(leer_numero(tabla_cofres, "cofres_mazmorra", "oro_minimo"));
    cofres.oro_maximo =
            static_cast<uint32_t>(leer_numero(tabla_cofres, "cofres_mazmorra", "oro_maximo"));
    if (cofres.oro_minimo > cofres.oro_maximo) {
        throw std::runtime_error("Configuracion invalida: oro_minimo > oro_maximo en cofres");
    }
}

float ConfiguracionJuego::get_minutos_por_dia() const { return minutos_por_dia; }
uint8_t ConfiguracionJuego::get_max_jugadores() const { return max_jugadores; }
const ConfigJugador& ConfiguracionJuego::get_jugador() const { return jugador; }
const ConfigEnemigos& ConfiguracionJuego::get_enemigos() const { return enemigos; }
const ConfigTrampas& ConfiguracionJuego::get_trampas() const { return trampas; }
const ConfigCofres& ConfiguracionJuego::get_cofres() const { return cofres; }
const ConfigCodigos& ConfiguracionJuego::get_codigos_info() const {return codigos_info;}
