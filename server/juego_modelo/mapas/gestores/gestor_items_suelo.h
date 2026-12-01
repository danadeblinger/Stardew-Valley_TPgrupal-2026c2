#ifndef GESTOR_ITEMS_SUELO_H
#define GESTOR_ITEMS_SUELO_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/persistencia/datos_persistencia.h"

struct ItemSuelo {
    uint32_t id;
    TipoObjeto tipo;
    uint8_t cantidad;
    Hitbox hitbox;
};

class GestorItemsSuelo {
private:
    const std::string& nombre_mapa;
    uint32_t siguiente_id;
    std::unordered_map<uint32_t, ItemSuelo> items;

    uint32_t agregar(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos);
    EstadoObjeto estado_de(TipoObjeto tipo) const;

public:
    explicit GestorItemsSuelo(const std::string& nombre_mapa);

    void soltar(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos,
                ResultadoAccionCliente& resultado);
    void procesar_recoleccion(std::unordered_map<uint32_t, Jugador>& jugadores,
                              ResultadoAccionCliente& resultado);
    bool hay_en_zona(const Hitbox& zona) const;
    void limpiar();

    void cargar_items(const std::vector<DataItemSuelo>& items);
    std::vector<DataItemSuelo> obtener_datos() const;
    void agregar_a_snapshot(std::vector<ObjetoAgregadoMensaje>& salida) const;
};

#endif
