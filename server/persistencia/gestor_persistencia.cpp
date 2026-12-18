#include "gestor_persistencia.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "common/common_constantes.h"

GestorPersistencia::GestorPersistencia(std::string directorio):
        directorio(std::move(directorio)), parser() {}

std::filesystem::path GestorPersistencia::ruta_de(uint32_t id_partida) const {
    return directorio / ("partida_" + std::to_string(id_partida) + ".toml");
}

std::filesystem::path GestorPersistencia::ruta_indice() const { return directorio / "indice.toml"; }

bool GestorPersistencia::existe_partida(uint32_t id_partida) const {
    return std::filesystem::exists(ruta_de(id_partida));
}

uint32_t GestorPersistencia::obtener_nuevo_id_partida() const {
    std::lock_guard<std::mutex> lock(mtx_indice);
    const std::filesystem::path ruta = ruta_indice();

    toml::table tabla =
            std::filesystem::exists(ruta) ? parser.parsear_archivo(ruta.string()) : toml::table{};
    const uint32_t id_asignado = parser.leer_uint32(tabla, "proximo_id", 1);
    parser.guardar_int64(tabla, "proximo_id", id_asignado + 1);
    parser.guardar_archivo(ruta.string(), tabla);
    return id_asignado;
}

bool GestorPersistencia::existe_partida_de(const std::string& duenio,
                                           const std::string& nombre_partida) const {
    std::lock_guard<std::mutex> lock(mtx_indice);
    const std::filesystem::path ruta = ruta_indice();
    if (!std::filesystem::exists(ruta)) {
        return false;
    }

    const toml::table tabla = parser.parsear_archivo(ruta.string());
    for (const toml::table* entry: parser.leer_tablas(tabla, "partidas")) {
        if (parser.leer_string(*entry, "duenio", "") == duenio &&
            parser.leer_string(*entry, "nombre", "") == nombre_partida) {
            return true;
        }
    }
    return false;
}

toml::array GestorPersistencia::guardar_inventario(const InventarioDTO& inventario) const {
    toml::array items;
    for (const CasilleroDTO& casillero: inventario.casilleros) {
        if (casillero.esta_vacio || casillero.objeto == TipoObjeto::NINGUNO ||
            casillero.cantidad == 0) {
            continue;
        }
        toml::table tabla;
        parser.guardar_int64(tabla, "objeto", static_cast<std::int64_t>(casillero.objeto));
        parser.guardar_int64(tabla, "cantidad", casillero.cantidad);
        parser.guardar_int64(tabla, "calidad", static_cast<std::int64_t>(casillero.calidad));
        // cppcheck-suppress useStlAlgorithm
        items.push_back(std::move(tabla));
    }
    return items;
}

InventarioDTO GestorPersistencia::leer_inventario(const toml::table& tabla) const {
    InventarioDTO inventario;
    inventario.capacidad_maxima = parser.leer_uint8(tabla, "capacidad_maxima", 0);

    for (const toml::table* item_tabla: parser.leer_tablas(tabla, "inventario")) {
        CasilleroDTO casillero{};
        casillero.objeto = static_cast<TipoObjeto>(parser.leer_uint32(*item_tabla, "objeto", 0));
        casillero.cantidad = parser.leer_uint8(*item_tabla, "cantidad", 0);
        casillero.calidad = static_cast<Calidad>(parser.leer_uint8(*item_tabla, "calidad", 0));
        casillero.esta_vacio = (casillero.objeto == TipoObjeto::NINGUNO && casillero.cantidad == 0);


        if (!casillero.esta_vacio) {
            // cppcheck-suppress useStlAlgorithm
            inventario.casilleros.push_back(casillero);
        }
    }
    return inventario;
}

toml::table GestorPersistencia::guardar_jugador(const DataJugador& jugador) const {
    toml::table tabla;
    parser.guardar_string(tabla, "nombre", jugador.nombre);
    parser.guardar_string(tabla, "mapa", jugador.mapa);
    parser.guardar_float(tabla, "x", jugador.x);
    parser.guardar_float(tabla, "y", jugador.y);
    parser.guardar_int64(tabla, "oro", jugador.oro);
    parser.guardar_int64(tabla, "vida", jugador.vida);
    parser.guardar_int64(tabla, "energia", jugador.energia);
    parser.guardar_int64(tabla, "estilo_pelo", static_cast<std::uint8_t>(jugador.estilo_pelo));
    parser.guardar_int64(tabla, "color_remera", jugador.ropa.remera);
    parser.guardar_int64(tabla, "color_pantalon", jugador.ropa.pantalon);
    parser.guardar_int64(tabla, "capacidad_maxima", jugador.inventario.capacidad_maxima);
    parser.guardar_array(tabla, "inventario", guardar_inventario(jugador.inventario));
    return tabla;
}

DataJugador GestorPersistencia::leer_jugador(const toml::table& tabla) const {
    DataJugador jugador;
    jugador.nombre = parser.leer_string(tabla, "nombre", "");
    jugador.mapa = parser.leer_string(tabla, "mapa", "");
    jugador.x = parser.leer_float(tabla, "x", 0.0f);
    jugador.y = parser.leer_float(tabla, "y", 0.0f);
    jugador.oro = parser.leer_uint32(tabla, "oro", 0);
    jugador.vida = parser.leer_uint16(tabla, "vida", 0);
    jugador.energia = parser.leer_uint16(tabla, "energia", 0);
    const std::uint16_t pelo =
            parser.leer_uint16(tabla, "estilo_pelo", static_cast<std::uint16_t>(EstiloPelo::LONG));
    jugador.estilo_pelo =
            (pelo < CANTIDAD_ESTILOS_PELO) ? static_cast<EstiloPelo>(pelo) : EstiloPelo::LONG;
    jugador.ropa.remera = ColorRopa::validar(parser.leer_uint16(tabla, "color_remera", 0));
    jugador.ropa.pantalon = ColorRopa::validar(parser.leer_uint16(tabla, "color_pantalon", 0));
    jugador.inventario = leer_inventario(tabla);
    return jugador;
}

toml::table GestorPersistencia::guardar_tile_modificado(const DataTileModificado& tile) const {
    toml::table tabla;
    parser.guardar_int64(tabla, "x_tile", tile.x_tile);
    parser.guardar_int64(tabla, "y_tile", tile.y_tile);
    parser.guardar_int64(tabla, "id_suelo", tile.id_suelo);
    parser.guardar_bool(tabla, "plantable", tile.plantable);
    return tabla;
}

DataTileModificado GestorPersistencia::leer_tile_modificado(const toml::table& tabla) const {
    DataTileModificado tile;
    tile.x_tile = parser.leer_uint16(tabla, "x_tile", 0);
    tile.y_tile = parser.leer_uint16(tabla, "y_tile", 0);
    tile.id_suelo = parser.leer_uint32(tabla, "id_suelo", 0);
    tile.plantable = parser.leer_bool(tabla, "plantable", false);
    return tile;
}

toml::table GestorPersistencia::guardar_item_suelo(const DataItemSuelo& item) const {
    toml::table tabla;
    parser.guardar_int64(tabla, "tipo", static_cast<std::int64_t>(item.tipo));
    parser.guardar_int64(tabla, "cantidad", item.cantidad);
    parser.guardar_float(tabla, "x", item.x);
    parser.guardar_float(tabla, "y", item.y);
    return tabla;
}

DataItemSuelo GestorPersistencia::leer_item_suelo(const toml::table& tabla) const {
    DataItemSuelo item;
    item.tipo = static_cast<TipoObjeto>(parser.leer_uint32(tabla, "tipo", 0));
    item.cantidad = parser.leer_uint8(tabla, "cantidad", 0);
    item.x = parser.leer_float(tabla, "x", 0.0f);
    item.y = parser.leer_float(tabla, "y", 0.0f);
    return item;
}

toml::table GestorPersistencia::guardar_cultivo(const DataCultivo& cultivo) const {
    toml::table tabla;
    parser.guardar_float(tabla, "x", cultivo.x);
    parser.guardar_float(tabla, "y", cultivo.y);
    parser.guardar_int64(tabla, "fruto", static_cast<std::int64_t>(cultivo.fruto));
    parser.guardar_int64(tabla, "dias_crecimiento", cultivo.dias_crecimiento);
    parser.guardar_int64(tabla, "dias_actuales", cultivo.dias_actuales);
    parser.guardar_int64(tabla, "riegos_requeridos", cultivo.riegos_requeridos);
    parser.guardar_int64(tabla, "riegos_hoy", cultivo.riegos_hoy);
    parser.guardar_bool(tabla, "tolera_riego", cultivo.tolera_riego);
    parser.guardar_bool(tabla, "recosechable", cultivo.recosechable);
    parser.guardar_int64(tabla, "dias_recosecha", cultivo.dias_recosecha);
    parser.guardar_bool(tabla, "salto_riego_ayer", cultivo.salto_riego_ayer);
    parser.guardar_int64(tabla, "dias_retraso_riego", cultivo.dias_retraso_riego);
    parser.guardar_int64(tabla, "dias_listo_sin_cosechar", cultivo.dias_listo_sin_cosechar);
    parser.guardar_float(tabla, "tiempo_sin_regar", cultivo.tiempo_sin_regar);
    parser.guardar_float(tabla, "tiempo_listo_sin_cosechar", cultivo.tiempo_listo_sin_cosechar);
    return tabla;
}

DataCultivo GestorPersistencia::leer_cultivo(const toml::table& tabla) const {
    DataCultivo cultivo;
    cultivo.x = parser.leer_float(tabla, "x", 0.0f);
    cultivo.y = parser.leer_float(tabla, "y", 0.0f);
    cultivo.fruto = static_cast<TipoObjeto>(parser.leer_uint32(tabla, "fruto", 0));
    cultivo.dias_crecimiento = parser.leer_uint8(tabla, "dias_crecimiento", 0);
    cultivo.dias_actuales = parser.leer_uint8(tabla, "dias_actuales", 0);
    cultivo.riegos_requeridos = parser.leer_uint8(tabla, "riegos_requeridos", 0);
    cultivo.riegos_hoy = parser.leer_uint8(tabla, "riegos_hoy", 0);
    cultivo.tolera_riego = parser.leer_bool(tabla, "tolera_riego", false);
    cultivo.recosechable = parser.leer_bool(tabla, "recosechable", false);
    cultivo.dias_recosecha = parser.leer_uint8(tabla, "dias_recosecha", 0);
    cultivo.salto_riego_ayer = parser.leer_bool(tabla, "salto_riego_ayer", false);
    cultivo.dias_retraso_riego = parser.leer_uint32(tabla, "dias_retraso_riego", 0);
    cultivo.dias_listo_sin_cosechar = parser.leer_uint8(tabla, "dias_listo_sin_cosechar", 0);
    cultivo.tiempo_sin_regar = parser.leer_float(tabla, "tiempo_sin_regar", 0.0f);
    cultivo.tiempo_listo_sin_cosechar = parser.leer_float(tabla, "tiempo_listo_sin_cosechar", 0.0f);
    return cultivo;
}

toml::table GestorPersistencia::guardar_animal(const DataAnimal& animal) const {
    toml::table tabla;
    parser.guardar_float(tabla, "x", animal.x);
    parser.guardar_float(tabla, "y", animal.y);
    parser.guardar_int64(tabla, "tipo", static_cast<std::int64_t>(animal.tipo));
    parser.guardar_int64(tabla, "dias_sin_producir", animal.dias_sin_producir);
    parser.guardar_bool(tabla, "producto_listo", animal.producto_listo);
    parser.guardar_bool(tabla, "aviso_pendiente", animal.aviso_pendiente);
    return tabla;
}

DataAnimal GestorPersistencia::leer_animal(const toml::table& tabla) const {
    DataAnimal animal;
    animal.x = parser.leer_float(tabla, "x", 0.0f);
    animal.y = parser.leer_float(tabla, "y", 0.0f);
    animal.tipo = static_cast<TipoObjeto>(parser.leer_uint32(tabla, "tipo", 0));
    animal.dias_sin_producir = parser.leer_uint8(tabla, "dias_sin_producir", 0);
    animal.producto_listo = parser.leer_bool(tabla, "producto_listo", false);
    animal.aviso_pendiente = parser.leer_bool(tabla, "aviso_pendiente", false);
    return animal;
}

toml::table GestorPersistencia::guardar_cofre(const DataCofre& cofre) const {
    toml::table tabla;
    parser.guardar_float(tabla, "x", cofre.x);
    parser.guardar_float(tabla, "y", cofre.y);
    parser.guardar_string(tabla, "duenio", cofre.duenio);
    parser.guardar_int64(tabla, "capacidad_maxima", cofre.inventario.capacidad_maxima);
    parser.guardar_array(tabla, "inventario", guardar_inventario(cofre.inventario));
    return tabla;
}

DataCofre GestorPersistencia::leer_cofre(const toml::table& tabla) const {
    DataCofre cofre;
    cofre.x = parser.leer_float(tabla, "x", 0.0f);
    cofre.y = parser.leer_float(tabla, "y", 0.0f);
    cofre.duenio = parser.leer_string(tabla, "duenio", "");
    cofre.inventario = leer_inventario(tabla);
    return cofre;
}

toml::table GestorPersistencia::guardar_mapa(const DataMapa& mapa) const {
    toml::table tabla;
    parser.guardar_string(tabla, "nombre", mapa.nombre);

    toml::array tiles;

    for (const auto& tile: mapa.tiles_modificados) {
        // cppcheck-suppress useStlAlgorithm
        tiles.push_back(guardar_tile_modificado(tile));
    }
    parser.guardar_array(tabla, "tiles_modificados", std::move(tiles));

    toml::array items;

    for (const auto& item: mapa.items_suelo) {
        // cppcheck-suppress useStlAlgorithm
        items.push_back(guardar_item_suelo(item));
    }
    parser.guardar_array(tabla, "items_suelo", std::move(items));

    toml::array cultivos;

    for (const auto& cultivo: mapa.cultivos) {
        // cppcheck-suppress useStlAlgorithm
        cultivos.push_back(guardar_cultivo(cultivo));
    }
    parser.guardar_array(tabla, "cultivos", std::move(cultivos));

    toml::array animales;

    for (const auto& animal: mapa.animales) {
        // cppcheck-suppress useStlAlgorithm
        animales.push_back(guardar_animal(animal));
    }
    parser.guardar_array(tabla, "animales", std::move(animales));

    toml::array cofres;

    for (const auto& cofre: mapa.cofres) {
        // cppcheck-suppress useStlAlgorithm
        cofres.push_back(guardar_cofre(cofre));
    }
    parser.guardar_array(tabla, "cofres", std::move(cofres));

    toml::array camas;

    for (const DataCama& cama: mapa.camas) {
        // cppcheck-suppress useStlAlgorithm
        camas.push_back(guardar_cama(cama));
    }
    parser.guardar_array(tabla, "camas", std::move(camas));

    toml::array decoraciones;

    for (const DataDecoracion& deco: mapa.decoraciones) {
        // cppcheck-suppress useStlAlgorithm
        decoraciones.push_back(guardar_decoracion(deco));
    }
    parser.guardar_array(tabla, "decoraciones", std::move(decoraciones));

    return tabla;
}

DataMapa GestorPersistencia::leer_mapa(const toml::table& tabla) const {
    DataMapa mapa;
    mapa.nombre = parser.leer_string(tabla, "nombre", "");


    for (const toml::table* sub: parser.leer_tablas(tabla, "tiles_modificados")) {
        // cppcheck-suppress useStlAlgorithm
        mapa.tiles_modificados.push_back(leer_tile_modificado(*sub));
    }

    for (const toml::table* sub: parser.leer_tablas(tabla, "items_suelo")) {
        // cppcheck-suppress useStlAlgorithm
        mapa.items_suelo.push_back(leer_item_suelo(*sub));
    }

    for (const toml::table* sub: parser.leer_tablas(tabla, "cultivos")) {
        // cppcheck-suppress useStlAlgorithm
        mapa.cultivos.push_back(leer_cultivo(*sub));
    }

    for (const toml::table* sub: parser.leer_tablas(tabla, "animales")) {
        // cppcheck-suppress useStlAlgorithm
        mapa.animales.push_back(leer_animal(*sub));
    }

    for (const toml::table* sub: parser.leer_tablas(tabla, "cofres")) {
        // cppcheck-suppress useStlAlgorithm
        mapa.cofres.push_back(leer_cofre(*sub));
    }

    for (const toml::table* cama_tabla: parser.leer_tablas(tabla, "camas")) {
        // cppcheck-suppress useStlAlgorithm
        mapa.camas.push_back(leer_cama(*cama_tabla));
    }

    for (const toml::table* deco_tabla: parser.leer_tablas(tabla, "decoraciones")) {
        // cppcheck-suppress useStlAlgorithm
        mapa.decoraciones.push_back(leer_decoracion(*deco_tabla));
    }

    return mapa;
}

toml::array GestorPersistencia::guardar_sets_comunitarios(
        const std::vector<DataSetComunitario>& sets) const {
    toml::array sets_arr;
    for (const DataSetComunitario& set: sets) {
        toml::table set_tabla;
        parser.guardar_int64(set_tabla, "id", static_cast<std::int64_t>(set.id));

        toml::array progresos_arr;
        for (uint32_t progreso: set.progresos) {
            toml::table prog_tabla;

            parser.guardar_int64(prog_tabla, "valor", progreso);
            // cppcheck-suppress useStlAlgorithm
            progresos_arr.push_back(std::move(prog_tabla));
        }

        parser.guardar_array(set_tabla, "progresos", std::move(progresos_arr));
        // cppcheck-suppress useStlAlgorithm
        sets_arr.push_back(std::move(set_tabla));
    }
    return sets_arr;
}

std::vector<DataSetComunitario> GestorPersistencia::leer_sets_comunitarios(
        const toml::table& tabla) const {
    std::vector<DataSetComunitario> sets;
    for (const toml::table* set_tabla: parser.leer_tablas(tabla, "sets_comunitarios")) {
        DataSetComunitario set;
        set.id = static_cast<IdSet>(parser.leer_uint8(*set_tabla, "id", 0));
        for (const toml::table* prog_tabla: parser.leer_tablas(*set_tabla, "progresos")) {
            // cppcheck-suppress useStlAlgorithm
            set.progresos.push_back(parser.leer_uint32(*prog_tabla, "valor", 0));
        }
        // cppcheck-suppress useStlAlgorithm
        sets.push_back(std::move(set));
    }
    return sets;
}

toml::table GestorPersistencia::guardar_cama(const DataCama& cama) const {
    toml::table tabla;
    parser.guardar_string(tabla, "duenio", cama.duenio);
    parser.guardar_float(tabla, "x", cama.x);
    parser.guardar_float(tabla, "y", cama.y);
    parser.guardar_float(tabla, "ancho", cama.ancho);
    parser.guardar_float(tabla, "alto", cama.alto);
    parser.guardar_float(tabla, "despertar_x", cama.despertar_x);
    parser.guardar_float(tabla, "despertar_y", cama.despertar_y);
    return tabla;
}

DataCama GestorPersistencia::leer_cama(const toml::table& tabla) const {
    DataCama cama;
    cama.duenio = parser.leer_string(tabla, "duenio", "");
    cama.x = parser.leer_float(tabla, "x", 0.0f);
    cama.y = parser.leer_float(tabla, "y", 0.0f);
    cama.ancho = parser.leer_float(tabla, "ancho", 0.0f);
    cama.alto = parser.leer_float(tabla, "alto", 0.0f);
    cama.despertar_x = parser.leer_float(tabla, "despertar_x", 0.0f);
    cama.despertar_y = parser.leer_float(tabla, "despertar_y", 0.0f);
    return cama;
}

toml::table GestorPersistencia::guardar_decoracion(const DataDecoracion& decoracion) const {
    toml::table tabla;
    parser.guardar_int64(tabla, "tipo", static_cast<std::int64_t>(decoracion.tipo));
    parser.guardar_float(tabla, "x", decoracion.x);
    parser.guardar_float(tabla, "y", decoracion.y);
    return tabla;
}

DataDecoracion GestorPersistencia::leer_decoracion(const toml::table& tabla) const {
    DataDecoracion decoracion;
    decoracion.tipo = static_cast<TipoObjeto>(parser.leer_uint32(tabla, "tipo", 0));
    decoracion.x = parser.leer_float(tabla, "x", 0.0f);
    decoracion.y = parser.leer_float(tabla, "y", 0.0f);
    return decoracion;
}


// Guarda la metadata de la partida en indice.toml
void GestorPersistencia::actualizar_indice(const DataPartida& datos) const {
    std::lock_guard<std::mutex> lock(mtx_indice);
    const std::filesystem::path ruta = ruta_indice();

    toml::table raiz =
            std::filesystem::exists(ruta) ? parser.parsear_archivo(ruta.string()) : toml::table{};
    const uint32_t proximo_id = std::max(parser.leer_uint32(raiz, "proximo_id", 1), datos.id + 1);

    toml::array nuevas_partidas;
    for (const toml::table* entry: parser.leer_tablas(raiz, "partidas")) {
        if (parser.leer_uint32(*entry, "id", 0) != datos.id) {
            // cppcheck-suppress useStlAlgorithm
            nuevas_partidas.push_back(*entry);
        }
    }

    toml::table actual;
    parser.guardar_int64(actual, "id", datos.id);
    parser.guardar_string(actual, "nombre", datos.nombre);
    parser.guardar_string(actual, "duenio", datos.duenio);
    parser.guardar_int64(actual, "max_jugadores", datos.max_jugadores);
    parser.guardar_int64(actual, "codigo", datos.codigo.value_or(0));

    toml::array jugadores_arr;

    for (const DataJugador& jug: datos.jugadores) {
        // cppcheck-suppress useStlAlgorithm
        jugadores_arr.push_back(jug.nombre);
    }

    parser.guardar_array(actual, "jugadores", std::move(jugadores_arr));
    // cppcheck-suppress useStlAlgorithm
    nuevas_partidas.push_back(std::move(actual));

    toml::table nuevo_indice;
    parser.guardar_int64(nuevo_indice, "proximo_id", proximo_id);
    parser.guardar_array(nuevo_indice, "partidas", std::move(nuevas_partidas));
    parser.guardar_archivo(ruta.string(), nuevo_indice);
}

void GestorPersistencia::guardar_partida(uint32_t id_partida, const DataPartida& datos) const {
    std::filesystem::create_directories(directorio);

    toml::table tabla_principal;
    parser.guardar_int64(tabla_principal, "id", id_partida);
    parser.guardar_string(tabla_principal, "nombre", datos.nombre);
    parser.guardar_string(tabla_principal, "duenio", datos.duenio);
    parser.guardar_string(tabla_principal, "mundo", datos.mundo);
    parser.guardar_int64(tabla_principal, "dia_actual", datos.dia_actual);
    parser.guardar_int64(tabla_principal, "max_jugadores", datos.max_jugadores);
    if (datos.codigo.has_value()) {
        parser.guardar_int64(tabla_principal, "codigo", datos.codigo.value());
    }

    toml::array jugadores;

    for (const auto& jugador: datos.jugadores) {
        // cppcheck-suppress useStlAlgorithm
        jugadores.push_back(guardar_jugador(jugador));
    }
    parser.guardar_array(tabla_principal, "jugadores", std::move(jugadores));

    toml::array mapas;

    for (const auto& mapa: datos.mapas) {
        // cppcheck-suppress useStlAlgorithm
        mapas.push_back(guardar_mapa(mapa));
    }
    parser.guardar_array(tabla_principal, "mapas", std::move(mapas));
    parser.guardar_array(tabla_principal, "sets_comunitarios",
                         guardar_sets_comunitarios(datos.sets_comunitarios));

    parser.guardar_archivo(ruta_de(id_partida).string(), tabla_principal);
    actualizar_indice(datos);
}

std::optional<DataPartida> GestorPersistencia::cargar_partida(uint32_t id_partida) const {
    const std::filesystem::path ruta = ruta_de(id_partida);
    if (!std::filesystem::exists(ruta)) {
        return std::nullopt;
    }

    const toml::table config = parser.parsear_archivo(ruta.string());

    DataPartida datos;
    datos.id = parser.leer_uint32(config, "id", id_partida);
    datos.nombre = parser.leer_string(config, "nombre", "");
    datos.duenio = parser.leer_string(config, "duenio", "");
    datos.mundo = parser.leer_string(config, "mundo", "");
    datos.dia_actual = parser.leer_uint32(config, "dia_actual", 1);
    datos.max_jugadores = parser.leer_uint8(config, "max_jugadores", 4);

    if (config.contains("codigo")) {
        datos.codigo = parser.leer_uint32(config, "codigo", 0);
    } else {
        datos.codigo = std::nullopt;
    }


    for (const toml::table* t: parser.leer_tablas(config, "jugadores")) {
        // cppcheck-suppress useStlAlgorithm
        datos.jugadores.push_back(leer_jugador(*t));
    }

    for (const toml::table* t: parser.leer_tablas(config, "mapas")) {
        // cppcheck-suppress useStlAlgorithm
        datos.mapas.push_back(leer_mapa(*t));
    }
    datos.sets_comunitarios = leer_sets_comunitarios(config);

    return datos;
}

std::vector<InfoPartida> GestorPersistencia::listar_partidas_de(
        const std::string& nombre_personaje) const {
    std::lock_guard<std::mutex> lock(mtx_indice);
    std::vector<InfoPartida> resultado;
    const std::filesystem::path ruta = ruta_indice();
    if (!std::filesystem::exists(ruta)) {
        return resultado;
    }

    const toml::table tabla = parser.parsear_archivo(ruta.string());

    // Recorremos todas las partidas registradas en indice.toml
    for (const toml::table* entradas: parser.leer_tablas(tabla, "partidas")) {
        const std::string duenio = parser.leer_string(*entradas, "duenio", "");

        // Vemos si el jugador que pide la lista de partidas es dueño de una
        bool participa_en_partida = (duenio == nombre_personaje);

        // Si no es el dueño, nos fijamos entre los jugadores si esta como jugador invitado
        if (!participa_en_partida) {
            const auto invitados = parser.leer_strings(*entradas, "jugadores");
            participa_en_partida = std::find(invitados.begin(), invitados.end(),
                                             nombre_personaje) != invitados.end();
        }

        if (!participa_en_partida) {
            continue;
        }

        const uint32_t id = parser.leer_uint32(*entradas, "id", 0);
        const std::string nombre = parser.leer_string(*entradas, "nombre", "");
        const uint8_t max_jugadores = parser.leer_uint8(*entradas, "max_jugadores", 1);
        const uint32_t codigo = parser.leer_uint32(*entradas, "codigo", 0);

        // cppcheck-suppress useStlAlgorithm
        resultado.push_back(InfoPartida{id, nombre, duenio, 0, max_jugadores, codigo != 0});
    }
    return resultado;
}

std::optional<uint32_t> GestorPersistencia::buscar_partida_por_codigo(uint32_t codigo) const {
    std::lock_guard<std::mutex> lock(mtx_indice);
    if (codigo == 0) {
        return std::nullopt;
    }
    const std::filesystem::path ruta = ruta_indice();
    if (!std::filesystem::exists(ruta)) {
        return std::nullopt;
    }

    const toml::table tabla = parser.parsear_archivo(ruta.string());
    for (const toml::table* entry: parser.leer_tablas(tabla, "partidas")) {
        if (parser.leer_uint32(*entry, "codigo", 0) == codigo) {
            return parser.leer_uint32(*entry, "id", 0);
        }
    }
    return std::nullopt;
}
