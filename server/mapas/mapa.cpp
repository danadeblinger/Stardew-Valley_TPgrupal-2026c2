#include "mapa.h"

#include <cmath>


Mapa::Mapa(const std::string& ruta_archivo) { cargar_mapa(ruta_archivo); }

void Mapa::cargar_tiles(const toml::table& config) {
    const auto* matriz = config["tilemap"]["data"].as_array();
    const auto* defs = config["tilemap"]["tiles"].as_table();

    terreno.clear();
    terreno.reserve(ancho_en_tiles * alto_en_tiles);

    for (const auto& fila_def: *matriz) {
        auto* fila = fila_def.as_array();

        for (const auto& celda: *fila) {
            int tipo_terreno = static_cast<int>(*celda.value<int64_t>());

            std::string clave = std::to_string(tipo_terreno);
            auto* tipo_terreno_datos = (*defs)[clave].as_table();

            bool transitable = *(*tipo_terreno_datos)["transitable"].value<bool>();

            Tile tile{static_cast<TipoTerreno>(tipo_terreno), transitable};

            terreno.push_back(tile);
        }
    }
}


void Mapa::cargar_objetos_estaticos(const toml::table& config) {
    const auto* objetos = config["objeto_estatico"].as_array();

    objetos_estaticos.clear();

    if (objetos == nullptr) {
        return;
    }

    for (const auto& objeto_nodo: *objetos) {
        const auto* objeto = objeto_nodo.as_table();

        int tipo = static_cast<int>((*objeto)["tipo"].value_or(int64_t{0}));
        std::string nombre_obj = (*objeto)["nombre"].value_or(std::string{});
        float x = static_cast<float>((*objeto)["x"].value_or(0.0));
        float y = static_cast<float>((*objeto)["y"].value_or(0.0));
        float ancho = static_cast<float>((*objeto)["ancho"].value_or(0.0));
        float alto = static_cast<float>((*objeto)["alto"].value_or(0.0));
        bool es_interactivo = (*objeto)["es_interactivo"].value_or(false);

        Posicion posicion{x, y};
        Hitbox hitbox{posicion, ancho, alto};

        ObjetoEstatico objeto_estatico{nombre_obj, hitbox, static_cast<TipoObjetoEstatico>(tipo),
                                       es_interactivo};

        objetos_estaticos.push_back(objeto_estatico);
    }
}

bool Mapa::esta_dentro_de_los_limites(const Hitbox& hitbox) const {
    const Posicion& posicion = hitbox.get_posicion();

    float x = posicion.get_x();
    float y = posicion.get_y();

    float limite_derecho = x + hitbox.get_ancho();
    float limite_inferior = y + hitbox.get_alto();

    float ancho_mapa = ancho_en_tiles * tamano_tile;
    float alto_mapa = alto_en_tiles * tamano_tile;

    return x >= 0 && y >= 0 && limite_derecho <= ancho_mapa && limite_inferior <= alto_mapa;
}


// Comprueba si todos los tiles que ocupa la hitbox futura son transitables.
bool Mapa::tiles_son_transitables(const Hitbox& entidad_futura_hitbox) const {
    const Posicion& posicion = entidad_futura_hitbox.get_posicion();

    int tile_x_inicial = static_cast<int>(posicion.get_x() / tamano_tile);
    int tile_y_inicial = static_cast<int>(posicion.get_y() / tamano_tile);

    // Calculamos coordenadas del ultimo tile que ocupa la hitbox
    //  Se resta uno para no incluir el tile siguiente cuando el borde  de la hitbox coincide
    //  exactamente con el comienzo de ese tile
    int tile_x_final =
            static_cast<int>(std::ceil((posicion.get_x() + entidad_futura_hitbox.get_ancho()) /
                                       tamano_tile)) -
            1;
    int tile_y_final =
            static_cast<int>(std::ceil((posicion.get_y() + entidad_futura_hitbox.get_alto()) /
                                       tamano_tile)) -
            1;

    for (int tile_y = tile_y_inicial; tile_y <= tile_y_final; tile_y++) {
        for (int tile_x = tile_x_inicial; tile_x <= tile_x_final; tile_x++) {
            // Si alguno de los tiles no es transitable, la hitbox no puede ocupar esa posicion
            if (!get_tile(tile_x, tile_y).transitable) {
                return false;
            }
        }
    }
    return true;
}

const Tile& Mapa::get_tile(int tile_x, int tile_y) const {
    return terreno[tile_y * ancho_en_tiles + tile_x];
}

void Mapa::cargar_mapa(const std::string& ruta_archivo) {
    toml::table config = toml::parse_file(ruta_archivo);

    const auto& datos = config["mapa_datos"];

    nombre = datos["nombre"].value_or(std::string{});
    ancho_en_tiles = static_cast<int>(datos["ancho_en_tiles"].value_or(int64_t{0}));
    alto_en_tiles = static_cast<int>(datos["alto_en_tiles"].value_or(int64_t{0}));
    tamano_tile = static_cast<int>(datos["tamano_tile"].value_or(int64_t{0}));

    cargar_tiles(config);
    cargar_objetos_estaticos(config);
}

bool Mapa::puede_transitar(const Hitbox& entidad_futura_hitbox) const {
    return esta_dentro_de_los_limites(entidad_futura_hitbox) &&
           tiles_son_transitables(entidad_futura_hitbox);
}

bool Mapa::hay_colision(const Hitbox& entidad_futura_hitbox) const {
    // cppcheck-suppress useStlAlgorithm
    for (const auto& objeto: objetos_estaticos) {
        if (objeto.tipo == OBSTACULO_FISICO || objeto.tipo == PIEDRA_MINERAL) {
            if (entidad_futura_hitbox.colisiona_con(objeto.hitbox)) {
                return true;
            }
        }
    }
    return false;
}
