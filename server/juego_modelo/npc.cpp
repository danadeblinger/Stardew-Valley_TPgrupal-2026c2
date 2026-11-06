#include "npc.h"

Npc::Npc(uint32_t id, const std::string& mapa, Posicion pos, const std::string& nombre, const std::string& mensaje_bienvenida, bool rota_catalogo)
    : id(id),
      mapa_actual(mapa),
      posicion(pos),
      nombre(nombre),
      mensaje_bienvenida(mensaje_bienvenida),
      rota_catalogo(rota_catalogo) {}

void Npc::agregar_categoria_comprable(CategoriaObjeto obj) {
    categorias_comprables.insert(obj);
}

void Npc::agregar_objeto(TipoObjeto obj) {
    catalogo_venta.push_back(obj);
}

bool Npc::acepta_comprar(CategoriaObjeto obj) const {
    return categorias_comprables.count(obj)>0;
}

std::string Npc::get_mensaje_catalogo(const RegistroObjetos& registro) const {

    std::string mensaje = "Catálogo de venta:\n";

    for (TipoObjeto item : catalogo_venta) {
        const InfoObjeto& info = registro[item];
        mensaje += "- " + info.nombre + ": $" + std::to_string(info.precio_compra) + "\n";
    }

    return mensaje;
}
/*
void Npc::actualizar_catalogo_diario(const RegistroObjetos& registro) {
    if (!rota_catalogo) return;

    //rotar con un rng
}
  
*/
