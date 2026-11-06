#ifndef NPC_H
#define NPC_H

#include <string>
#include <vector>
#include <unordered_set>
#include <cstdint>

#include "common/common_constantes.h"

#include "common/posicion.h"
#include "registro_objetos.h"

class Npc {
private:
    uint32_t id;
    std::string mapa_actual;
    Posicion posicion;
    std::string nombre;
    std::string mensaje_bienvenida;

    std::unordered_set<CategoriaObjeto> categorias_comprables;
    std::vector<TipoObjeto> catalogo_venta;
    bool rota_catalogo;

public:
    Npc(uint32_t id, const std::string& mapa, Posicion pos, const std::string& nombre, const std::string& mensaje_bienvenida, bool rota_catalogo);

    uint32_t get_id() const;
    const std::string& get_mapa() const;
    const Posicion& get_posicion() const;
    const std::string& get_nombre() const;
    const std::string& get_mensaje_bienvenida() const;

    void agregar_categoria_comprable(CategoriaObjeto obj);
    void agregar_objeto(TipoObjeto obj);
    bool acepta_comprar(CategoriaObjeto obj) const;
    std::string get_mensaje_catalogo(const RegistroObjetos& registro) const;

    //void actualizar_catalogo_diario(const RegistroObjetos& registro);
};

#endif