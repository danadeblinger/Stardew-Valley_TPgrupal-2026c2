#ifndef REGISTRO_OBJETOS_H
#define REGISTRO_OBJETOS_H

#include <string>
#include <unordered_map>

#include <toml++/toml.hpp>

#include "common/common_constantes.h"

#include "mapa.h"

struct InfoObjeto {
    TipoObjeto id;
    std::string nombre;
    bool es_colocable;
    TipoObjetoEstatico tipo_estatico;
    uint16_t precio_compra;
    uint16_t precio_venta;

    // Si es colocable, opcionalmente el tamaño
    uint8_t ancho;
    uint8_t alto;
};

class RegistroObjetos {
private:
    std::unordered_map<TipoObjeto, InfoObjeto> items;

    // Colecciones especificas para los NPCs
    std::unordered_map<TipoObjeto, InfoObjeto> decorativos;
    std::unordered_map<TipoObjeto, InfoObjeto> semillas_cultivos;

    void cargar_grupo(const toml::table& cfg, const std::string& grupo,
                      std::unordered_map<TipoObjeto, InfoObjeto>& destino);
    void cargar_semillas_cultivos(const toml::table& cfg, const std::string& grupo);

public:
    RegistroObjetos();
    const InfoObjeto& operator[](TipoObjeto id) const;

    RegistroObjetos(const RegistroObjetos&) = delete;
    RegistroObjetos& operator=(const RegistroObjetos&) = delete;

    const std::unordered_map<TipoObjeto, InfoObjeto>& get_decorativos() const;
    const std::unordered_map<TipoObjeto, InfoObjeto>& get_semillas_cultivos() const;

    ~RegistroObjetos();
};

#endif
