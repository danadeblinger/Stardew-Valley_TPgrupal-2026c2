#include "registro_objetos.h"

#include <stdexcept>

#include "registro_objetos.h"

RegistroObjetos::RegistroObjetos() {
    toml::table config = toml::parse_file("server/configuracion/catalogo_objetos.toml");

    cargar_grupo(config, "herramientas", items);
    cargar_grupo(config, "minerales", items);
    cargar_grupo(config, "productos_granja", items);
    cargar_grupo(config, "decorativos", items);

    cargar_grupo(config, "decorativos", decorativos);
    cargar_grupo(config, "productos_granja", semillas_cultivos);
    semillas_cultivos.erase(TipoObjeto::LECHE);
    semillas_cultivos.erase(TipoObjeto::HUEVO);
}

void RegistroObjetos::cargar_grupo(const toml::table& config, const std::string& grupo,
                                   std::unordered_map<TipoObjeto, InfoObjeto>& destino) {
    if (auto* array_objs = config["objetos"][grupo].as_array()) {
        for (auto&& obj: *array_objs) {
            if (auto* obj_tbl = obj.as_table()) {
                InfoObjeto info;
                info.id = static_cast<TipoObjeto>(obj_tbl->at("id").value_or(int64_t{0}));
                info.nombre = obj_tbl->at("nombre").value_or(std::string("Desconocido"));
                info.es_colocable = obj_tbl->at("es_colocable").value_or(false);
                info.tipo_estatico = static_cast<TipoObjetoEstatico>(
                        obj_tbl->at("tipo_estatico").value_or(int64_t{0}));
                info.precio_compra =
                        static_cast<uint16_t>(obj_tbl->at("precio_compra").value_or(int64_t{0}));
                info.precio_venta =
                        static_cast<uint16_t>(obj_tbl->at("precio_venta").value_or(int64_t{0}));
                info.ancho = static_cast<uint8_t>(obj_tbl->at("ancho").value_or(int64_t{1}));
                info.alto = static_cast<uint8_t>(obj_tbl->at("alto").value_or(int64_t{1}));

                destino[info.id] = info;
            }
        }
    }
}

const InfoObjeto& RegistroObjetos::operator[](TipoObjeto id) const { return items.at(id); }

const std::unordered_map<TipoObjeto, InfoObjeto>& RegistroObjetos::get_decorativos() const {
    return decorativos;
}
const std::unordered_map<TipoObjeto, InfoObjeto>& RegistroObjetos::get_semillas_cultivos() const {
    return semillas_cultivos;
}

RegistroObjetos::~RegistroObjetos() {}
