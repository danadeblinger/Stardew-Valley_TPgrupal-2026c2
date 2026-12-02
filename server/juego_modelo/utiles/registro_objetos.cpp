#include "registro_objetos.h"

#include <cctype>
#include <utility>

RegistroObjetos::RegistroObjetos() {
    toml::table config = parser.parsear_archivo("server/configuracion/catalogo_objetos.toml");

    leer_calidades(config);

    const std::pair<std::string, CategoriaObjeto> grupos[] = {
            {"herramientas", CategoriaObjeto::HERRAMIENTA},
            {"minerales", CategoriaObjeto::MINERAL},
            {"productos_granja", CategoriaObjeto::PRODUCTO_GRANJA},
            {"semillas", CategoriaObjeto::SEMILLA},
            {"decorativos", CategoriaObjeto::DECORATIVO},
            {"muebles", CategoriaObjeto::MUEBLE},
            {"animales", CategoriaObjeto::ANIMAL},
    };

    for (const auto& [grupo, categoria]: grupos) {
        for (auto& info: leer_grupo(config, grupo, categoria)) {
            TipoObjeto id = info.id;
            if (categoria == CategoriaObjeto::HERRAMIENTA) {
                auto herramienta = crear_herramienta(id);
                herramientas.emplace(id, std::move(herramienta));
            }

            items.emplace(id, std::move(info));
            por_categoria[categoria].push_back(id);
        }
    }
}

std::unique_ptr<Herramienta> RegistroObjetos::crear_herramienta(TipoObjeto id) const {
    switch (id) {
        case TipoObjeto::PICO:
            return std::make_unique<Pico>();
        case TipoObjeto::REGADERA:
            return std::make_unique<Regadera>();
        case TipoObjeto::PALA:
            return std::make_unique<Pala>();
        case TipoObjeto::ESPADA:
            return std::make_unique<Espada>();
        default:
            return nullptr;
    }
}

const Herramienta* RegistroObjetos::get_herramienta(TipoObjeto id) const {
    auto it = herramientas.find(id);
    if (it == herramientas.end()) {
        return nullptr;
    }
    return it->second.get();
}

void RegistroObjetos::leer_calidades(const toml::table& config) {
    const std::pair<std::string, Calidad> calidades[] = {
            {"base", Calidad::BASE},           {"bueno", Calidad::BUENO},
            {"excelente", Calidad::EXCELENTE}, {"increible", Calidad::INCREIBLE},
            {"perfecta", Calidad::PERFECTA},
    };

    const toml::table* tabla_calidades = config["calidades"].as_table();

    for (const auto& [nombre, calidad]: calidades) {
        multiplicadores_calidad[calidad] =
                tabla_calidades ? parser.leer_float(*tabla_calidades, nombre, 1.0f) : 1.0f;
    }
}


std::vector<InfoObjeto> RegistroObjetos::leer_grupo(const toml::table& config,
                                                    const std::string& grupo,
                                                    CategoriaObjeto categoria) const {
    std::vector<InfoObjeto> resultado;

    const toml::array* lista = config["objetos"][grupo].as_array();
    if (lista == nullptr) {
        return resultado;
    }

    for (const auto& nodo: *lista) {
        const toml::table* tabla = nodo.as_table();

        InfoObjeto info;
        info.id = static_cast<TipoObjeto>(parser.leer_uint32(*tabla, "id", 0));
        info.nombre = parser.leer_string(*tabla, "nombre", "");
        info.categoria = categoria;
        info.es_colocable =
                (categoria == CategoriaObjeto::DECORATIVO || categoria == CategoriaObjeto::MUEBLE);
        info.es_regalable =
                (categoria != CategoriaObjeto::HERRAMIENTA && info.id != TipoObjeto::CAMA);
        info.precio_compra = parser.leer_uint16(*tabla, "precio_compra", 0);
        info.precio_venta = parser.leer_uint16(*tabla, "precio_venta", 0);
        info.ancho_px = parser.leer_uint16(*tabla, "ancho_px", TAMANIO_TILE);
        info.alto_px = parser.leer_uint16(*tabla, "alto_px", TAMANIO_TILE);
        resultado.push_back(info);
    }
    return resultado;
}


const InfoObjeto& RegistroObjetos::operator[](TipoObjeto id) const { return items.at(id); }

// items.count(id) devuelve 1 si existe ese id
// Devuelve 0 si no existe.
bool RegistroObjetos::existe(TipoObjeto id) const { return items.count(id) > 0; }

float RegistroObjetos::get_multiplicador_calidad(Calidad calidad) const {
    return multiplicadores_calidad.at(calidad);
}

std::vector<const InfoObjeto*> RegistroObjetos::de_categoria(CategoriaObjeto categoria) const {
    std::vector<const InfoObjeto*> resultado;
    const auto it = por_categoria.find(categoria);
    if (it == por_categoria.end()) {
        return resultado;
    }
    for (TipoObjeto id: it->second) {
        // cppcheck-suppress useStlAlgorithm
        resultado.push_back(&items.at(id));
    }
    return resultado;
}

// convierte el texto bien, ej mayuscula que sea miniscula o que si hay espacio se lea como _
std::string RegistroObjetos::normalizar(const std::string& texto) const {
    std::string resultado;
    for (const char c: texto) {
        resultado +=
                (c == ' ') ? '_' : static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    const std::string prefijo = PREFIJO_ORBE;
    if (resultado.compare(0, prefijo.size(), prefijo) == 0) {
        resultado.erase(0, prefijo.size());
    }
    return resultado;
}

std::string RegistroObjetos::pasar_a_singular(const std::string& nombre) const {
    std::string resultado;
    for (char caracter: nombre) {
        if (caracter == '_') {
            if (!resultado.empty() && resultado.back() == 's') {
                resultado.pop_back();
            }
        }
        resultado += caracter;
    }
    if (!resultado.empty() && resultado.back() == 's') {
        resultado.pop_back();
    }
    return resultado;
}


// busca un objeto por su nombre y devuelve su identificador (tmb tiene en cuenta los plurales)
std::optional<TipoObjeto> RegistroObjetos::buscar_por_nombre(const std::string& nombre) const {
    const std::string buscado = pasar_a_singular(normalizar(nombre));
    for (const auto& [id, info]: items) {
        const std::string candidato = pasar_a_singular(normalizar(info.nombre));
        if (buscado == candidato) {
            return id;
        }
    }
    return std::nullopt;
}


RegistroObjetos::~RegistroObjetos() {}
