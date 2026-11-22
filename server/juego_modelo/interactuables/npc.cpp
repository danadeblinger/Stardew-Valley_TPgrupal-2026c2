#include "npc.h"

#include <algorithm>
#include <cmath>
#include <optional>

Npc::Npc(uint32_t id, TipoObjeto tipo_npc, const Hitbox& hitbox, const RegistroObjetos& registro,
         const std::string& nombre, const std::string& mensaje_bienvenida,
         const std::vector<TipoObjeto>& catalogo_completo,
         const std::vector<CategoriaObjeto>& categorias_comprables):
        Interactuable(id, TipoInteractuable::NPC, tipo_npc, true, hitbox),
        registro(registro),
        nombre(nombre),
        mensaje_bienvenida(mensaje_bienvenida),
        catalogo_completo(catalogo_completo),
        catalogo_del_dia(catalogo_completo),
        categorias_comprables(categorias_comprables) {}

void Npc::decir(const Jugador& jugador, const std::string& texto,
    ResultadoAccionCliente& resultado) const {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::NPC, nombre, texto});
}

// click sobre el comerciante y saluda, dice que comandos entiende y queda hablando con el jugador
void Npc::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    
    jugador.hablar_con(id);
    std::string texto_completo = mensaje_bienvenida + "\nComandos:";
    
    if (!catalogo_completo.empty()) {
        texto_completo += " /consultar_catalogo, /comprar <item> <cantidad>";
    }
    
    if (!categorias_comprables.empty()) {
        texto_completo += " /vender <item> <cantidad>";
    }

    decir(jugador, texto_completo, resultado);
    jugador.gastar_energia(COSTO_ENERGIA_POR_ACCION);
}

uint32_t Npc::precio_de_compra_con_mercado(uint32_t precio_base, const Mercado& mercado) const {
    return precio_base * mercado.porcentaje_compra / DIVISOR_PORCENTAJE;
}

void Npc::consultar_catalogo(Jugador& jugador, const Mercado& mercado, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::NPC, nombre, armar_mensaje_catalogo(mercado)});
}

void Npc::comprar(Jugador& jugador, const std::string& item, uint8_t cantidad, const Mercado& mercado, 
    ResultadoAccionCliente& resultado) {
    
    const std::optional<TipoObjeto> objeto = registro.buscar_por_nombre(item);
    
    if (!objeto || !vende(*objeto)) {
        decir(jugador, "No vendo '" + item + "'. Probá con /consultar_catalogo.", resultado);
        return;
    }
    
    const InfoObjeto& info = registro[*objeto];
    const uint32_t precio_total =
        precio_de_compra_con_mercado(info.precio_compra, mercado) * cantidad;
    
    if (!jugador.tiene_lugar_para_objeto(*objeto, Calidad::BASE, cantidad)) {
        decir(jugador, "No tenés lugar en el inventario para eso.", resultado);
        return;
    }

    if (!jugador.gastar_oro(precio_total)) {
        decir(jugador, "No te alcanza el oro: necesitás " + std::to_string(precio_total) + ".",
              resultado);
        return;
    }

    jugador.guardar_objeto(*objeto, Calidad::BASE, cantidad);
    resultado.a_jugador(jugador.get_id(), InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    
    decir(jugador, "Compra exitosa: " + std::to_string(cantidad) + " x " + info.nombre + " por " +    
        std::to_string(precio_total) + " monedas.", resultado);
}

void Npc::vender(Jugador& jugador, const std::string& item, uint8_t cantidad, const Mercado& mercado, 
    ResultadoAccionCliente& resultado) {
    
    const std::optional<TipoObjeto> objeto = registro.buscar_por_nombre(item);
    if (!objeto) {
        decir(jugador, "No conozco ningun objeto llamado '" + item + "'.", resultado);
        return;
    }
    
    const InfoObjeto& info = registro[*objeto];
    
    if (!acepta_comprar(info.categoria)) {
        decir(jugador, "No estoy dispuesto a comprar eso.", resultado);
        return;
    }

    if (contar_en_inventario(jugador, *objeto) < cantidad) {
        decir(jugador, "No tenés " + std::to_string(cantidad) + " de " + info.nombre + ".",
              resultado);
        return;
    }

    const uint32_t ganancia = retirar_y_cobrar(jugador, *objeto, cantidad, mercado);
    jugador.agregar_oro(ganancia);
    resultado.a_jugador(jugador.get_id(), InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    decir(jugador,
        "Venta exitosa: " + std::to_string(cantidad) + " x " + info.nombre + " por " +
            std::to_string(ganancia) + " monedas.",
        resultado);
}

uint32_t Npc::contar_en_inventario(const Jugador& jugador, TipoObjeto objeto) const {
    uint32_t total = 0;
    
    for (uint8_t i = 0; i < INVENTARIO_JUGADOR_CAPACIDAD; ++i) {
        const std::optional<Casillero> casillero = jugador.get_objeto_usado(i);
        if (casillero && casillero->objeto == objeto) {
            total += casillero->cantidad;
        }
    }
    
    return total;
}

// calcula el precio teniendo en cuenta la calidad
uint32_t Npc::precio_de_venta(TipoObjeto objeto, Calidad calidad, const Mercado& mercado) const {
    const float precio = registro[objeto].precio_venta * registro.get_multiplicador_calidad(calidad) *
        static_cast<float>(mercado.porcentaje_venta) /
        static_cast<float>(DIVISOR_PORCENTAJE);
    return static_cast<uint32_t>(std::lround(precio));
}

// Saca la cant pedida de los casilleros que tengan el objeto y suma lo que vale cada uno
uint32_t Npc::retirar_y_cobrar(Jugador& jugador, TipoObjeto objeto, uint8_t cantidad, const Mercado& mercado) const {
    uint32_t ganancia = 0;
    uint8_t restante = cantidad;
    
    for (uint8_t i = 0; i < INVENTARIO_JUGADOR_CAPACIDAD && restante > 0; ++i) {
        const std::optional<Casillero> casillero = jugador.get_objeto_usado(i);
        
        if (!casillero || casillero->objeto != objeto) {
            continue;
        }
        
        const uint8_t a_vender = std::min(restante, casillero->cantidad);
        
        jugador.retirar_objeto(i, a_vender);
        ganancia += precio_de_venta(objeto, casillero->calidad, mercado) * a_vender;
        restante -= a_vender;
    }
    
    return ganancia;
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

std::string Npc::armar_mensaje_catalogo(const Mercado& mercado) const {
    std::string mensaje = "Catálogo de " + nombre + ":\n";

    for (TipoObjeto id_item : catalogo_del_dia) {
        if (registro.existe(id_item)) {
            const InfoObjeto& info = registro[id_item];
            mensaje += "- " + info.nombre + ": $" +
                std::to_string(precio_de_compra_con_mercado(info.precio_compra, mercado)) + "\n";
        }
    }
    return mensaje;
}


const std::string& Npc::get_nombre() const { return nombre; }

const std::string& Npc::get_mensaje_bienvenida() const { return mensaje_bienvenida; }
