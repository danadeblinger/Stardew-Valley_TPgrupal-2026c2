#ifndef GESTOR_DECORACIONES_H
#define GESTOR_DECORACIONES_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/estructura/mapa.h"
#include "server/juego_modelo/mapas/objetos/cofres.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/registro_objetos.h"
#include "server/persistencia/datos_persistencia.h"

struct ItemDecoracion {
    uint32_t id;
    TipoObjeto tipo;
    Posicion posicion;
    Hitbox hitbox;
};

class ColisionesMapa;

class GestorDecoraciones {
private:
    const Mapa& mapa;
    const RegistroObjetos& registro;
    Cofres& cofres;
    uint32_t siguiente_id;
    std::unordered_map<uint32_t, ItemDecoracion> decoraciones;

    Hitbox hitbox_de(TipoObjeto tipo, uint16_t x_tile, uint16_t y_tile) const;
    bool es_cuadro(TipoObjeto tipo) const;
    bool ubicacion_valida(TipoObjeto tipo, const Hitbox& zona,
                          const ColisionesMapa& colisiones) const;
    uint32_t agregar(TipoObjeto tipo, const Posicion& pos, const Hitbox& zona);
    void cargar(const DataDecoracion& data);

public:
    GestorDecoraciones(const Mapa& mapa, const RegistroObjetos& registro, Cofres& cofres);

    bool colocar(Jugador& jugador, uint8_t casillero, TipoObjeto tipo, uint16_t tile_x,
                 uint16_t tile_y, const std::unordered_map<uint32_t, Jugador>& jugadores,
                 const ColisionesMapa& colisiones, ResultadoAccionCliente& resultado);

    bool bloquea_en(const Hitbox& hitbox) const;
    bool hay_en_zona(const Hitbox& zona) const;

    void cargar_decoraciones(const std::vector<DataDecoracion>& datos);
    std::vector<DataDecoracion> obtener_datos() const;
    void agregar_a_snapshot(std::vector<ObjetoAgregadoMensaje>& salida) const;
};

#endif
