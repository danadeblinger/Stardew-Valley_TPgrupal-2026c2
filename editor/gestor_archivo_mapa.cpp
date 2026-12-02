#include "gestor_archivo_mapa.h"

#include <algorithm>
#include <filesystem>
#include <stdexcept>
#include <utility>
#include <vector>

void GestorArchivoMapa::validar_nombre(const std::string& nombre) {
    if (nombre.empty()) {
        throw std::runtime_error("El nombre del mapa no puede estar vacio");
    }
    for (const char c: nombre) {
        const bool valido = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                            (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!valido) {
            throw std::runtime_error("El nombre solo puede tener letras, numeros, '_' y '-'");
        }
    }
}
void GestorArchivoMapa::validar_tipo(int tipo) {
    if (!(0 <= tipo && tipo < CANTIDAD_TIPOS_MAPA)) {
        throw std::runtime_error("Tipo de mapa invalido");
    }
}
void GestorArchivoMapa::validar_tamanio(int ancho, int alto) {
    if (!(TAMANIO_MINIMO_MAPA <= ancho && ancho <= TAMANIO_MAXIMO_MAPA &&
          TAMANIO_MINIMO_MAPA <= alto && alto <= TAMANIO_MAXIMO_MAPA))
        throw std::runtime_error("Tamaño de mapa fuera de los limites");
}

void GestorArchivoMapa::validar_en_lista(const std::string& valor,
                                         std::span<const char* const> permitidos,
                                         const std::string& que) {
    const bool esta = std::any_of(permitidos.begin(), permitidos.end(),
                                  [&](const char* permitido) { return valor == permitido; });
    if (!esta) {
        throw std::runtime_error(que + " invalido: '" + valor + "'");
    }
}

void GestorArchivoMapa::validar_en_mapa(int x, int y, const Mapa& mapa, const std::string& que) {
    if (x < 0 || x >= mapa.ancho || y < 0 || y >= mapa.alto) {
        throw std::runtime_error(que + " fuera del mapa: (" + std::to_string(x) + ", " +
                                 std::to_string(y) + ")");
    }
}

void GestorArchivoMapa::validar_elementos(const Mapa& mapa) {
    for (const Enemigo& e: mapa.enemigos) {
        validar_en_lista(e.tipo, TIPOS_ENEMIGO, "Tipo de enemigo");
        validar_en_lista(e.llama, TIPOS_LLAMA, "Tipo de llama");
        validar_en_mapa(e.x, e.y, mapa, "Enemigo");
        if (e.tipo == "vampiro") {
            if (!e.pareja.has_value()) {
                throw std::runtime_error("El vampiro en (" + std::to_string(e.x) + ", " +
                                         std::to_string(e.y) + ") necesita pareja");
            }
            validar_en_mapa(e.pareja->first, e.pareja->second, mapa, "Pareja del vampiro");
        }
    }
    for (const Trampa& t: mapa.trampas) {
        validar_en_lista(t.tipo, TIPOS_TRAMPA, "Tipo de trampa");
        validar_en_mapa(t.x, t.y, mapa, "Trampa");
    }
    for (const Mineral& m: mapa.minerales) {
        validar_en_lista(m.tipo, TIPOS_MINERAL, "Tipo de mineral");
        validar_en_mapa(m.x, m.y, mapa, "Mineral");
    }
    for (const NPC& n: mapa.npcs) {
        validar_en_lista(n.tipo, TIPOS_NPC, "Tipo de NPC");
        validar_en_mapa(n.x, n.y, mapa, "NPC");
    }
    for (const SetComunitario& s: mapa.sets_comunitarios) {
        validar_en_lista(s.set, SETS_COMUNITARIOS, "Set comunitario");
        validar_en_mapa(s.x, s.y, mapa, "Set comunitario");
    }
    for (const Portal& p: mapa.portales) {
        if (p.destino.empty()) {
            throw std::runtime_error("Un portal no tiene mapa destino");
        }
        validar_en_mapa(p.x, p.y, mapa, "Portal");
    }
    for (const Aparicion& a: mapa.apariciones) {
        validar_en_mapa(a.x, a.y, mapa, "Aparicion");
    }
    for (const CofreOro& c: mapa.cofres_oro) {
        validar_en_mapa(c.x, c.y, mapa, "Cofre");
    }
    for (const Cama& c: mapa.camas) {
        validar_en_mapa(c.x, c.y, mapa, "Cama");
    }
}

Mapa GestorArchivoMapa::cargar_desde(const std::string& ruta_archivo) const {
    Mapa mapa;
    const toml::table raiz = parser.parsear_archivo(ruta_archivo);

    const toml::table* tabla_mapa = raiz["mapa"].as_table();
    if (tabla_mapa == nullptr) {
        throw std::runtime_error("El archivo no tiene la seccion [mapa]");
    }

    mapa.nombre = parser.leer_string(*tabla_mapa, "nombre", "");
    mapa.tipo = parser.leer_int16(*tabla_mapa, "tipo", 0);
    mapa.ancho = parser.leer_int16(*tabla_mapa, "ancho", 0);
    mapa.alto = parser.leer_int16(*tabla_mapa, "alto", 0);

    this->validar_nombre(mapa.nombre);
    this->validar_tipo(mapa.tipo);
    this->validar_tamanio(mapa.ancho, mapa.alto);
    this->validar_elementos(mapa);

    leer_capas(mapa, raiz);
    leer_elementos(mapa, raiz);

    return mapa;
}
void GestorArchivoMapa::leer_capas(Mapa& mapa, const toml::table& raiz) const {
    const int ancho = mapa.ancho;
    const int alto = mapa.alto;
    const toml::table* tabla_capas = raiz["capas"].as_table();

    for (int c = 0; c < CANTIDAD_CAPAS; ++c) {
        matriz& capa = mapa.tiles[c];
        capa.assign(alto, std::vector<int>(ancho, 0));

        if (tabla_capas == nullptr) {
            continue;
        }
        const toml::array* filas = (*tabla_capas)[NOMBRES_CAPA[c]].as_array();
        if (filas == nullptr) {
            continue;
        }

        if (static_cast<int>(filas->size()) != alto) {
            throw std::runtime_error(std::string("Capa ") + NOMBRES_CAPA[c] +
                                     ": cantidad de filas incorrecta");
        }
        for (int y = 0; y < alto; ++y) {
            const toml::array* fila = (*filas)[y].as_array();
            if (fila == nullptr || static_cast<int>(fila->size()) != ancho) {
                throw std::runtime_error(std::string("Capa ") + NOMBRES_CAPA[c] + ", fila " +
                                         std::to_string(y) + ": cantidad de columnas incorrecta");
            }
            for (int x = 0; x < ancho; ++x) {
                capa[y][x] = static_cast<int>((*fila)[x].value_or(static_cast<int64_t>(0)));
            }
        }
    }
}
void GestorArchivoMapa::leer_elementos(Mapa& mapa, const toml::table& raiz) const {
    for (const toml::table* t: parser.leer_tablas(raiz, "aparicion")) {
        mapa.apariciones.push_back(
                Aparicion{parser.leer_int16(*t, "x", 0), parser.leer_int16(*t, "y", 0)});
    }
    for (const toml::table* t: parser.leer_tablas(raiz, "portal")) {
        Portal p;
        p.x = parser.leer_int16(*t, "x", 0);
        p.y = parser.leer_int16(*t, "y", 0);
        p.ancho = parser.leer_int16(*t, "ancho", 1);
        p.alto = parser.leer_int16(*t, "alto", 1);
        p.destino = parser.leer_string(*t, "destino", "");
        p.destino_x = parser.leer_int16(*t, "destino_x", 0);
        p.destino_y = parser.leer_int16(*t, "destino_y", 0);
        p.escalera = parser.leer_bool(*t, "escalera", false);
        mapa.portales.push_back(p);
    }
    for (const toml::table* t: parser.leer_tablas(raiz, "enemigo")) {
        Enemigo e;
        e.tipo = parser.leer_string(*t, "tipo", "esqueleto");
        e.x = parser.leer_int16(*t, "x", 0);
        e.y = parser.leer_int16(*t, "y", 0);
        e.llama = parser.leer_string(*t, "llama", "azul");
        if (t->contains("pareja_x") && t->contains("pareja_y")) {
            e.pareja = std::make_pair(parser.leer_int16(*t, "pareja_x", 0),
                                      parser.leer_int16(*t, "pareja_y", 0));
        }
        mapa.enemigos.push_back(e);
    }
    for (const toml::table* t: parser.leer_tablas(raiz, "trampa")) {
        mapa.trampas.push_back(Trampa{parser.leer_string(*t, "tipo", "pinches"),
                                      parser.leer_int16(*t, "x", 0),
                                      parser.leer_int16(*t, "y", 0)});
    }
    for (const toml::table* t: parser.leer_tablas(raiz, "cofre_oro")) {
        mapa.cofres_oro.push_back(
                CofreOro{parser.leer_int16(*t, "x", 0), parser.leer_int16(*t, "y", 0)});
    }
    for (const toml::table* t: parser.leer_tablas(raiz, "mineral")) {
        mapa.minerales.push_back(Mineral{parser.leer_string(*t, "tipo", "carbon"),
                                         parser.leer_int16(*t, "x", 0),
                                         parser.leer_int16(*t, "y", 0)});
    }
    for (const toml::table* t: parser.leer_tablas(raiz, "npc")) {
        mapa.npcs.push_back(NPC{parser.leer_string(*t, "tipo", "marnie"),
                                parser.leer_int16(*t, "x", 0), parser.leer_int16(*t, "y", 0)});
    }
    for (const toml::table* t: parser.leer_tablas(raiz, "cama")) {
        mapa.camas.push_back(Cama{parser.leer_int16(*t, "x", 0), parser.leer_int16(*t, "y", 0),
                                  parser.leer_int16(*t, "ancho", 1),
                                  parser.leer_int16(*t, "alto", 1)});
    }
    for (const toml::table* t: parser.leer_tablas(raiz, "set_comunitario")) {
        mapa.sets_comunitarios.push_back(SetComunitario{
                parser.leer_string(*t, "set", "dinero"), parser.leer_int16(*t, "x", 0),
                parser.leer_int16(*t, "y", 0), parser.leer_int16(*t, "ancho", 1),
                parser.leer_int16(*t, "alto", 1)});
    }
}

toml::table GestorArchivoMapa::armar_tabla(const Mapa& mapa) const {
    toml::table raiz;

    toml::table tabla_mapa;
    parser.guardar_string(tabla_mapa, "nombre", mapa.nombre);
    parser.guardar_int64(tabla_mapa, "tipo", mapa.tipo);
    parser.guardar_int64(tabla_mapa, "ancho", mapa.ancho);
    parser.guardar_int64(tabla_mapa, "alto", mapa.alto);
    parser.guardar_tabla(raiz, "mapa", std::move(tabla_mapa));

    toml::table tabla_capas;
    for (int c = 0; c < CANTIDAD_CAPAS; ++c) {
        parser.guardar_array(tabla_capas, NOMBRES_CAPA[c], armar_capa(mapa, static_cast<Capa>(c)));
    }
    parser.guardar_tabla(raiz, "capas", std::move(tabla_capas));

    guardar_elementos(mapa, raiz);
    return raiz;
}
toml::array GestorArchivoMapa::armar_capa(const Mapa& mapa, Capa capa) const {
    toml::array filas;
    for (int y = 0; y < mapa.alto; ++y) {
        toml::array fila;
        for (int x = 0; x < mapa.ancho; ++x) {
            fila.push_back(static_cast<int64_t>(mapa.tiles.at(static_cast<int>(capa)).at(y).at(x)));
        }
        filas.push_back(std::move(fila));
    }
    return filas;
}
void GestorArchivoMapa::guardar_elementos(const Mapa& mapa, toml::table& raiz) const {
    if (!mapa.apariciones.empty()) {
        toml::array lista;
        for (const Aparicion& a: mapa.apariciones) {
            toml::table t;
            parser.guardar_int64(t, "x", a.x);
            parser.guardar_int64(t, "y", a.y);
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "aparicion", std::move(lista));
    }
    if (!mapa.portales.empty()) {
        toml::array lista;
        for (const Portal& p: mapa.portales) {
            toml::table t;
            parser.guardar_int64(t, "x", p.x);
            parser.guardar_int64(t, "y", p.y);
            parser.guardar_int64(t, "ancho", p.ancho);
            parser.guardar_int64(t, "alto", p.alto);
            parser.guardar_string(t, "destino", p.destino);
            parser.guardar_int64(t, "destino_x", p.destino_x);
            parser.guardar_int64(t, "destino_y", p.destino_y);
            if (p.escalera) {
                parser.guardar_bool(t, "escalera", true);
            }
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "portal", std::move(lista));
    }
    if (!mapa.enemigos.empty()) {
        toml::array lista;
        for (const Enemigo& e: mapa.enemigos) {
            toml::table t;
            parser.guardar_string(t, "tipo", e.tipo);
            parser.guardar_int64(t, "x", e.x);
            parser.guardar_int64(t, "y", e.y);
            parser.guardar_string(t, "llama", e.llama);
            if (e.pareja.has_value()) {
                parser.guardar_int64(t, "pareja_x", e.pareja->first);
                parser.guardar_int64(t, "pareja_y", e.pareja->second);
            }
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "enemigo", std::move(lista));
    }
    if (!mapa.trampas.empty()) {
        toml::array lista;
        for (const Trampa& tr: mapa.trampas) {
            toml::table t;
            parser.guardar_string(t, "tipo", tr.tipo);
            parser.guardar_int64(t, "x", tr.x);
            parser.guardar_int64(t, "y", tr.y);
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "trampa", std::move(lista));
    }
    if (!mapa.cofres_oro.empty()) {
        toml::array lista;
        for (const CofreOro& c: mapa.cofres_oro) {
            toml::table t;
            parser.guardar_int64(t, "x", c.x);
            parser.guardar_int64(t, "y", c.y);
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "cofre_oro", std::move(lista));
    }
    if (!mapa.minerales.empty()) {
        toml::array lista;
        for (const Mineral& m: mapa.minerales) {
            toml::table t;
            parser.guardar_string(t, "tipo", m.tipo);
            parser.guardar_int64(t, "x", m.x);
            parser.guardar_int64(t, "y", m.y);
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "mineral", std::move(lista));
    }
    if (!mapa.npcs.empty()) {
        toml::array lista;
        for (const NPC& n: mapa.npcs) {
            toml::table t;
            parser.guardar_string(t, "tipo", n.tipo);
            parser.guardar_int64(t, "x", n.x);
            parser.guardar_int64(t, "y", n.y);
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "npc", std::move(lista));
    }
    if (!mapa.camas.empty()) {
        toml::array lista;
        for (const Cama& c: mapa.camas) {
            toml::table t;
            parser.guardar_int64(t, "x", c.x);
            parser.guardar_int64(t, "y", c.y);
            parser.guardar_int64(t, "ancho", c.ancho);
            parser.guardar_int64(t, "alto", c.alto);
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "cama", std::move(lista));
    }
    if (!mapa.sets_comunitarios.empty()) {
        toml::array lista;
        for (const SetComunitario& s: mapa.sets_comunitarios) {
            toml::table t;
            parser.guardar_string(t, "set", s.set);
            parser.guardar_int64(t, "x", s.x);
            parser.guardar_int64(t, "y", s.y);
            parser.guardar_int64(t, "ancho", s.ancho);
            parser.guardar_int64(t, "alto", s.alto);
            lista.push_back(std::move(t));
        }
        parser.guardar_array(raiz, "set_comunitario", std::move(lista));
    }
}

std::optional<Mapa> GestorArchivoMapa::cargar(const std::string& ruta_archivo) const {
    try {
        return cargar_desde(ruta_archivo);
    } catch (...) {
        return std::nullopt;
    }
    return std::nullopt;
}

std::string GestorArchivoMapa::guardar(const Mapa& mapa, const std::string& carpeta) const {
    if (mapa.ancho <= 0 || mapa.alto <= 0 || mapa.nombre.empty()) {
        throw std::runtime_error("No hay un mapa para guardar");
    }
    this->validar_nombre(mapa.nombre);
    this->validar_tipo(mapa.tipo);
    this->validar_tamanio(mapa.ancho, mapa.alto);
    this->validar_elementos(mapa);
    const std::string ruta =
            (std::filesystem::path(carpeta) / (mapa.nombre + EXTENSION_MAPA)).string();
    parser.guardar_archivo(ruta, armar_tabla(mapa));
    return ruta;
}
