#include "npc.h"

#include <algorithm>

Npc::Npc(uint32_t id, const Hitbox& hitbox, const RegistroObjetos& registro,
         const std::string& nombre, const std::string& mensaje_bienvenida,
         const std::vector<TipoObjeto>& catalogo_completo,
         const std::vector<CategoriaObjeto>& categorias_comprables):
        Interactuable(id, TipoInteractuable::NPC, TipoObjeto::NINGUNO, true, hitbox),
        registro(registro),
        nombre(nombre),
        mensaje_bienvenida(mensaje_bienvenida),
        catalogo_completo(catalogo_completo),
        catalogo_del_dia(catalogo_completo),  // Por ahora muestra completo, no tenemos lo de
                                              // cambiar el catalogo
        categorias_comprables(categorias_comprables) {

    armar_mensaje_catalogo();
}

void Npc::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    std::string texto_completo = mensaje_bienvenida + "\nComandos:";
    if (!catalogo_completo.empty()) {
        texto_completo += " /consultar_catalogo, /comprar [item] [cant]";
    }
    if (!categorias_comprables.empty()) {
        texto_completo += " /vender [item] [cant]";
    }

    MensajeChat msj_npc{TipoChat::NPC, nombre, texto_completo};
    resultado.a_jugador(jugador.get_id(), msj_npc);
    jugador.gastar_energia(COSTO_ENERGIA_POR_ACCION);
}

void Npc::al_terminar_dia(ResultadoAccionCliente& /*resultado*/) {
    return;  // aca luego iria actualizar_catalogo en caso que rotee el catalogo
}

bool Npc::vende(TipoObjeto objeto) const {
    return std::any_of(catalogo_del_dia.begin(), catalogo_del_dia.end(),
                       [objeto](TipoObjeto item) { return item == objeto; });
}

bool Npc::acepta_comprar(CategoriaObjeto categoria_obj) const {
    return std::any_of(
            categorias_comprables.begin(), categorias_comprables.end(),
            [categoria_obj](CategoriaObjeto categoria) { return categoria == categoria_obj; });
}

void Npc::armar_mensaje_catalogo() {
    mensaje_catalogo = "Catálogo de " + nombre + ":\n";
    for (TipoObjeto id_item: catalogo_del_dia) {
        if (registro.existe(id_item)) {
            const InfoObjeto& info = registro[id_item];
            mensaje_catalogo +=
                    "- " + info.nombre + ": $" + std::to_string(info.precio_compra) + "\n";
        }
    }
}


const std::string& Npc::get_nombre() const { return nombre; }

const std::string& Npc::get_mensaje_bienvenida() const { return mensaje_bienvenida; }

const std::string& Npc::get_mensaje_catalogo() const { return mensaje_catalogo; }
