#include "configuracion_juego.h"

#include <stdexcept>

ConfiguracionJuego::ConfiguracionJuego(const std::string& ruta) {
    const toml::table config = parser.parsear_archivo(ruta);
    leer_juego(config);
    leer_jugador(config);
    leer_enemigos(config);
    leer_trampas_y_cofres(config);
    leer_cultivos_y_animales(config);
    leer_minerales(config);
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

ConfigEnemigo ConfiguracionJuego::leer_enemigo(const toml::table& tabla) const {
    ConfigEnemigo cfg;
    cfg.vida = parser.leer_uint16(tabla, "vida", 0);
    cfg.danio = parser.leer_uint16(tabla, "danio", 0);
    cfg.velocidad = parser.leer_float(tabla, "velocidad", 0.0F);
    cfg.rango_vision = parser.leer_float(tabla, "rango_vision", 0.0F);
    cfg.rango_ataque = parser.leer_float(tabla, "rango_ataque", 0.0F);
    cfg.cooldown = parser.leer_float(tabla, "cooldown", 0.0F);
    return cfg;
}

ConfigTrampa ConfiguracionJuego::leer_trampa(const toml::table& tabla) const {
    ConfigTrampa cfg;
    cfg.danio = parser.leer_uint16(tabla, "danio", 0);
    cfg.segundos_inactiva = parser.leer_float(tabla, "segundos_inactiva", 0.0F);
    cfg.segundos_activa = parser.leer_float(tabla, "segundos_activa", 0.0F);
    return cfg;
}

ConfigCultivo ConfiguracionJuego::leer_cultivo(const toml::table& tabla, TipoObjeto fruto) const {
    ConfigCultivo cfg;
    cfg.fruto = fruto;
    cfg.dias_crecimiento = parser.leer_uint8(tabla, "dias_crecimiento", 0);
    cfg.riegos_requeridos = parser.leer_uint8(tabla, "riegos_requeridos", 0);
    cfg.tolera_riego = parser.leer_bool(tabla, "tolera_riego", false);
    cfg.recosechable = parser.leer_bool(tabla, "recosechable", false);
    cfg.dias_recosecha = parser.leer_uint8(tabla, "dias_recosecha", 0);
    return cfg;
}

ConfigAnimal ConfiguracionJuego::leer_animal(const toml::table& tabla) const {
    ConfigAnimal cfg;
    cfg.velocidad = parser.leer_float(tabla, "velocidad", 0.0F);
    cfg.dias_produccion = parser.leer_uint8(tabla, "dias_produccion", 0);
    cfg.max_por_granja = parser.leer_uint8(tabla, "max_por_granja", 0);
    return cfg;
}

void ConfiguracionJuego::leer_juego(const toml::table& config) {
    const toml::table& juego = leer_tabla(config, "juego");
    const std::string velocidad = parser.leer_string(juego, "velocidad_dia", "");
    if (velocidad.empty()) {
        throw std::runtime_error("Configuracion invalida: falta 'velocidad_dia' en [juego]");
    }

    minutos_por_dia = parser.leer_float(leer_tabla(config, "velocidad_dia"), velocidad, 0.0F);
    max_jugadores = parser.leer_uint8(juego, "max_jugadores", 0);

    if (minutos_por_dia <= 0.0F || max_jugadores == 0) {
        throw std::runtime_error(
                "Configuracion invalida: minutos por dia y jugadores deben ser > 0");
    }

    codigos_info.codigo_min = parser.leer_uint32(juego, "codigo_min", 0);
    codigos_info.codigo_max = parser.leer_uint32(juego, "codigo_max", 0);
    if (codigos_info.codigo_min == 0 || codigos_info.codigo_min > codigos_info.codigo_max) {
        throw std::runtime_error(
                "Configuracion invalida: codigo_min debe ser mayor 0 y menor a codigo_max");
    }
}

void ConfiguracionJuego::leer_jugador(const toml::table& config) {
    const toml::table& tabla = leer_tabla(config, "jugador");
    jugador.vida_inicial = parser.leer_uint16(tabla, "vida_inicial", 0);
    jugador.energia_inicial = parser.leer_uint16(tabla, "energia_inicial", 0);
    jugador.danio_espada = parser.leer_uint16(tabla, "danio_espada", 0);
    jugador.velocidad = parser.leer_float(tabla, "velocidad", 0.0F);

    if (jugador.vida_inicial == 0 || jugador.energia_inicial == 0) {
        throw std::runtime_error("Configuracion invalida: vida y energia iniciales deben ser > 0");
    }
}

void ConfiguracionJuego::leer_enemigos(const toml::table& config) {
    const toml::table& tabla = leer_tabla(config, "enemigos");
    enemigos.esqueleto = leer_enemigo(leer_tabla(tabla, "esqueleto"));
    enemigos.orco = leer_enemigo(leer_tabla(tabla, "orco"));
    enemigos.vampiro = leer_enemigo(leer_tabla(tabla, "vampiro"));
    enemigos.vampira = leer_enemigo(leer_tabla(tabla, "vampira"));

    const toml::table& calavera = leer_tabla(tabla, "calavera");
    enemigos.calavera.vida = parser.leer_uint16(calavera, "vida", 0);
    enemigos.calavera.danio_llama = parser.leer_uint16(calavera, "danio_llama", 0);
    enemigos.calavera.velocidad_llama = parser.leer_float(calavera, "velocidad_llama", 0.0F);
    enemigos.calavera.rango_vision = parser.leer_float(calavera, "rango_vision", 0.0F);
    enemigos.calavera.cooldown = parser.leer_float(calavera, "cooldown", 0.0F);
}

void ConfiguracionJuego::leer_trampas_y_cofres(const toml::table& config) {
    const toml::table& tabla = leer_tabla(config, "trampas");
    trampas.pinches = leer_trampa(leer_tabla(tabla, "pinches"));
    trampas.lanzallamas = leer_trampa(leer_tabla(tabla, "lanzallamas"));

    const toml::table& tabla_cofres = leer_tabla(config, "cofres_mazmorra");
    cofres.oro_minimo = parser.leer_uint32(tabla_cofres, "oro_minimo", 0);
    cofres.oro_maximo = parser.leer_uint32(tabla_cofres, "oro_maximo", 0);
    if (cofres.oro_minimo > cofres.oro_maximo) {
        throw std::runtime_error("Configuracion invalida: oro_minimo > oro_maximo");
    }
}

void ConfiguracionJuego::leer_cultivos_y_animales(const toml::table& config) {
    const toml::table& tabla_cultivos = leer_tabla(config, "cultivos");
    cultivos[TipoObjeto::SEMILLA_FRUTILLA] =
            leer_cultivo(leer_tabla(tabla_cultivos, "frutilla"), TipoObjeto::FRUTILLA);
    cultivos[TipoObjeto::SEMILLA_CEBOLLA_VERDEO] =
            leer_cultivo(leer_tabla(tabla_cultivos, "cebolla"), TipoObjeto::CEBOLLA_VERDEO);
    cultivos[TipoObjeto::SEMILLA_PAPA] =
            leer_cultivo(leer_tabla(tabla_cultivos, "papa"), TipoObjeto::PAPA);
    cultivos[TipoObjeto::SEMILLA_CALABAZA] =
            leer_cultivo(leer_tabla(tabla_cultivos, "calabaza"), TipoObjeto::CALABAZA);

    const toml::table& tabla_animales = leer_tabla(config, "animales");
    animales.vaca = leer_animal(leer_tabla(tabla_animales, "vaca"));
    animales.gallina = leer_animal(leer_tabla(tabla_animales, "gallina"));
}

ConfigMineral ConfiguracionJuego::leer_mineral(const toml::table& tabla, TipoObjeto recurso,
                                               TipoObjeto tipo_roca) const {
    ConfigMineral cfg;
    cfg.recurso = recurso;
    cfg.tipo_roca = tipo_roca;
    cfg.golpes_totales = parser.leer_uint8(tabla, "golpes", 0);
    if (cfg.golpes_totales == 0) {
        throw std::runtime_error("Configuracion invalida: golpes de mineral debe ser mayor a 0");
    }
    return cfg;
}

void ConfiguracionJuego::leer_minerales(const toml::table& config) {
    const toml::table& tabla = leer_tabla(config, "minerales");
    minerales[TipoObjeto::CARBON] =
            leer_mineral(leer_tabla(tabla, "carbon"), TipoObjeto::CARBON, TipoObjeto::ROCA_CARBON);
    minerales[TipoObjeto::LAPISLAZULI] =
            leer_mineral(leer_tabla(tabla, "lapislazuli"), TipoObjeto::LAPISLAZULI,
                         TipoObjeto::ROCA_LAPISLAZULI);
    minerales[TipoObjeto::PLATA] =
            leer_mineral(leer_tabla(tabla, "plata"), TipoObjeto::PLATA, TipoObjeto::ROCA_PLATA);
    minerales[TipoObjeto::ORO] =
            leer_mineral(leer_tabla(tabla, "oro"), TipoObjeto::ORO, TipoObjeto::ROCA_ORO);
}

float ConfiguracionJuego::get_minutos_por_dia() const { return minutos_por_dia; }

uint8_t ConfiguracionJuego::get_max_jugadores() const { return max_jugadores; }

const ConfigJugador& ConfiguracionJuego::get_jugador() const { return jugador; }

const ConfigEnemigos& ConfiguracionJuego::get_enemigos() const { return enemigos; }

const ConfigTrampas& ConfiguracionJuego::get_trampas() const { return trampas; }

const ConfigCofres& ConfiguracionJuego::get_cofres() const { return cofres; }

const ConfigCodigos& ConfiguracionJuego::get_codigos_info() const { return codigos_info; }

const ConfigAnimales& ConfiguracionJuego::get_animales() const { return animales; }

const ConfigCultivo* ConfiguracionJuego::get_cultivo(TipoObjeto semilla) const {
    const auto it = cultivos.find(semilla);
    return it == cultivos.end() ? nullptr : &it->second;
}

const ConfigMineral* ConfiguracionJuego::get_mineral(TipoObjeto recurso) const {
    const auto it = minerales.find(recurso);
    return it == minerales.end() ? nullptr : &it->second;
}
