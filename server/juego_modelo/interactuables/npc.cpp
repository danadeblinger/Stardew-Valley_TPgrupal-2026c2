#include "npc.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>

Npc::Npc(TipoObjeto tipo_npc, const RegistroObjetos& registro, const std::string& nombre,
         const std::string& mensaje_bienvenida, const std::vector<TipoObjeto>& catalogo_completo,
         const std::vector<CategoriaObjeto>& categorias_comprables):
        tipo_npc(tipo_npc),
        registro(registro),
        nombre(nombre),
        mensaje_bienvenida(mensaje_bienvenida),
        catalogo_completo(catalogo_completo),
        catalogo_del_dia(catalogo_completo),
        categorias_comprables(categorias_comprables) {
    if (tipo_npc == TipoObjeto::NPC_ROBIN) {
        renovar_catalogo();
    }
}

void Npc::renovar_catalogo() {
    catalogo_del_dia = catalogo_completo;
    rng.mezclar(catalogo_del_dia);
    catalogo_del_dia.resize(ITEMS_CATALOGO_DEL_DIA);
}

void Npc::al_terminar_dia() {
    if (tipo_npc == TipoObjeto::NPC_ROBIN) {
        renovar_catalogo();
    }
}

void Npc::decir(const Jugador& jugador, const std::string& texto, ResultadoAccionCliente& resultado,
                TipoChat tipo) const {
    resultado.a_jugador(jugador.get_id(), MensajeChat{tipo, nombre, texto});
}

void Npc::saludar(uint32_t id_npc, Jugador& jugador, ResultadoAccionCliente& resultado) {
    jugador.hablar_con(id_npc);
    std::string texto_completo = mensaje_bienvenida + PREFIJO_COMANDOS_NPC;

    if (!catalogo_completo.empty()) {
        texto_completo += CMD_NPC_COMPRA;
    }

    if (!categorias_comprables.empty()) {
        texto_completo += CMD_NPC_VENTA;
    }

    decir(jugador, texto_completo, resultado);
    jugador.gastar_energia(COSTO_ENERGIA_POR_ACCION);
}


void Npc::consultar_catalogo(const Jugador& jugador, const Mercado& mercado,
                             ResultadoAccionCliente& resultado) {
    if (catalogo_del_dia.empty()) {
        decir(jugador, MSG_NPC_NO_VENDE_NADA, resultado);
        return;
    }
    decir(jugador, armar_mensaje_catalogo(mercado), resultado);
}

void Npc::comprar(Jugador& jugador, const std::string& item, uint8_t cantidad,
                  const Mercado& mercado, ResultadoAccionCliente& resultado) {
    const std::optional<TipoObjeto> objeto = registro.buscar_por_nombre(item);

    if (!objeto || !vende(*objeto)) {
        decir(jugador, std::string(MSG_NPC_NO_VENDE_PREFIJO) + item + MSG_NPC_NO_VENDE_SUFIJO,
              resultado);
        return;
    }

    const InfoObjeto& info = registro[*objeto];
    const uint32_t precio_total = precio_de_compra(*objeto, mercado) * cantidad;

    if (!jugador.tiene_lugar_para_objeto(*objeto, Calidad::BASE, cantidad)) {
        decir(jugador, MSG_SIN_ESPACIO, resultado);
        return;
    }

    if (!jugador.gastar_oro(precio_total)) {
        decir(jugador,
              std::string(MSG_NPC_ORO_INSUFICIENTE_PREFIJO) + std::to_string(precio_total) + ".",
              resultado);
        return;
    }

    jugador.guardar_objeto(*objeto, Calidad::BASE, cantidad);
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});

    decir(jugador,
          std::string(MSG_COMPRA_PREFIJO) + std::to_string(cantidad) + SEPARADOR_CANTIDAD_ITEM +
                  info.nombre + MSG_PREFIJO_POR + std::to_string(precio_total) + MSG_MONEDAS_SUFIJO,
          resultado, TipoChat::COMPRA);
}


void Npc::vender(Jugador& jugador, const std::string& item, uint8_t cantidad,
                 const Mercado& mercado, ResultadoAccionCliente& resultado) {
    const std::optional<TipoObjeto> objeto = registro.buscar_por_nombre(item);
    if (!objeto) {
        decir(jugador, std::string(MSG_NPC_OBJETO_DESCONOCIDO_PREFIJO) + item + "'.", resultado);
        return;
    }

    const InfoObjeto& info = registro[*objeto];

    if (!acepta_comprar(info.categoria)) {
        if (categorias_comprables.empty()) {
            decir(jugador, MSG_NPC_NO_COMPRA_NADA, resultado);
        } else {
            decir(jugador, MSG_NPC_NO_COMPRA + descripcion_categorias_comprables() + ".",
                  resultado);
        }
        return;
    }

    if (jugador.contar_objeto(*objeto) < cantidad) {
        decir(jugador,
              std::string(MSG_NPC_ITEMS_INSUFICIENTES_PREFIJO) + std::to_string(cantidad) +
                      SEPARADOR_DE + info.nombre + ".",
              resultado);
        return;
    }

    const uint32_t ganancia = retirar_y_cobrar(jugador, *objeto, cantidad, mercado);
    jugador.agregar_oro(ganancia);
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    decir(jugador,
          std::string(MSG_VENTA_PREFIJO) + std::to_string(cantidad) + SEPARADOR_CANTIDAD_ITEM +
                  info.nombre + MSG_PREFIJO_POR + std::to_string(ganancia) + MSG_MONEDAS_SUFIJO,
          resultado, TipoChat::VENTA);
}

uint32_t Npc::precio_de_venta(TipoObjeto objeto, Calidad calidad, const Mercado& mercado) const {
    const float precio =
            registro[objeto].precio_venta * registro.get_multiplicador_calidad(calidad) *
            static_cast<float>(mercado.porcentaje_venta) / static_cast<float>(DIVISOR_PORCENTAJE);
    return static_cast<uint32_t>(std::lround(precio));
}

uint32_t Npc::retirar_y_cobrar(Jugador& jugador, TipoObjeto objeto, uint8_t cantidad,
                               const Mercado& mercado) const {
    const std::vector<Casillero> retirados = jugador.retirar_objetos(objeto, cantidad);
    return std::accumulate(retirados.begin(), retirados.end(), uint32_t{0},
                           [&](uint32_t total, const Casillero& retirado) {
                               return total + precio_de_venta(objeto, retirado.calidad, mercado) *
                                                      retirado.cantidad;
                           });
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

uint32_t Npc::precio_de_compra(TipoObjeto objeto, const Mercado& mercado) const {
    return static_cast<uint32_t>(registro[objeto].precio_compra) * mercado.porcentaje_compra /
           DIVISOR_PORCENTAJE;
}

std::string Npc::armar_mensaje_catalogo(const Mercado& mercado) const {
    std::string mensaje = std::string(PREFIJO_CATALOGO_NPC) + nombre + ":\n";

    for (TipoObjeto id_item: catalogo_del_dia) {
        if (registro.existe(id_item)) {
            mensaje += "- " + registro[id_item].nombre + SEPARADOR_PRECIO_CATALOGO +
                       std::to_string(precio_de_compra(id_item, mercado)) + "\n";
        }
    }
    return mensaje;
}

const char* Npc::nombre_de_categoria(CategoriaObjeto categoria) const {
    switch (categoria) {
        case CategoriaObjeto::HERRAMIENTA:
            return NOMBRE_CATEGORIA_HERRAMIENTA;
        case CategoriaObjeto::MINERAL:
            return NOMBRE_CATEGORIA_MINERAL;
        case CategoriaObjeto::PRODUCTO_GRANJA:
            return NOMBRE_CATEGORIA_PRODUCTO_GRANJA;
        case CategoriaObjeto::SEMILLA:
            return NOMBRE_CATEGORIA_SEMILLA;
        case CategoriaObjeto::DECORATIVO:
            return NOMBRE_CATEGORIA_DECORATIVO;
        case CategoriaObjeto::MUEBLE:
            return NOMBRE_CATEGORIA_MUEBLE;
        case CategoriaObjeto::ANIMAL:
            return NOMBRE_CATEGORIA_ANIMAL;
        default:
            throw std::invalid_argument("Categoria de objeto desconocida");
    }
}

std::string Npc::descripcion_categorias_comprables() const {
    std::string texto;
    for (std::size_t i = 0; i < categorias_comprables.size(); ++i) {
        if (i > 0) {
            texto += SEPARADOR_CATEGORIAS;
        }
        texto += nombre_de_categoria(categorias_comprables[i]);
    }
    return texto;
}

const std::string& Npc::get_nombre() const { return nombre; }

TipoObjeto Npc::get_tipo() const { return tipo_npc; }
