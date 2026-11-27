#ifndef INTERACTUABLE_H
#define INTERACTUABLE_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/hitbox.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/mercado.h"

class Jugador;
class MundoMapa;

enum class TipoInteractuable : std::uint8_t {
    NPC,
    COFRE,
    CAMA,
    DECORACION,
    CULTIVO,
    ANIMAL,
    MINERAL,
    TRAMPA,
    COFRE_MAZMORRA,
    SET_COMUNITARIO
};

class Interactuable {
protected:
    uint32_t id;
    TipoInteractuable tipo;
    TipoObjeto subtipo;  // NINGUNO si no corresponde. Para los cultivos, subtipo refiere al objeto
                         // que se obtiene al cosecharlo
    bool bloquea_paso;

    Hitbox hitbox;

public:
    Interactuable(uint32_t id, TipoInteractuable tipo, TipoObjeto tipo_objeto, bool bloquea_paso,
                  Hitbox hitbox);

    uint32_t get_id() const;
    TipoInteractuable get_tipo() const;
    TipoObjeto get_subtipo() const;
    virtual TipoObjeto get_tipo_para_cliente() const;
    virtual Direccion get_orientacion() const;
    bool bloquea() const;
    const Hitbox& get_hitbox() const;

    virtual void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) = 0;
    virtual void actualizar(float delta_time, MundoMapa& mundo, const std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado);
    virtual void al_terminar_dia(ResultadoAccionCliente& resultado);
    virtual bool debe_ser_eliminado() const;
    virtual bool regar(Jugador& jugador, ResultadoAccionCliente& resultado);
    virtual bool picar(Jugador& jugador, ResultadoAccionCliente& resultado);
    virtual void cuidar(Jugador& jugador, ResultadoAccionCliente& resultado);
    virtual void recibir_deposito(Jugador& jugador, uint8_t casillero, uint8_t cantidad,
        ResultadoAccionCliente& resultado);
    virtual void entregar_retiro(Jugador& jugador, uint8_t casillero, uint8_t cantidad,
        ResultadoAccionCliente& resultado);
    virtual uint16_t danio_actual() const;
    
    // true si es la primera vez que este objeto golpea al jugador
    virtual bool registrar_golpe(uint32_t id_jugador);
    virtual std::optional<AnimalDTO> get_animal_dto() const;

    virtual std::optional<IdSet> get_set() const;

    virtual EstadoObjeto get_estado() const;

    // true si este objeto se ve afectado por la herramienta que el jugador tiene en la mano
    // y si es false, significa interactuar, es decir, abrir, hablar, cosechar
    virtual bool responde_a_herramienta(TipoObjeto herramienta) const;

    virtual void consultar_catalogo(Jugador& jugador, const Mercado& mercado, ResultadoAccionCliente& resultado);
    
    virtual void comprar(Jugador& jugador, const std::string& item, uint8_t cantidad,
        const Mercado& mercado, ResultadoAccionCliente& resultado);

    virtual void vender(Jugador& jugador, const std::string& item, uint8_t cantidad,
        const Mercado& mercado, ResultadoAccionCliente& resultado);

    virtual bool obtener_punto_aparicion_de(const std::string& duenio, Posicion& posicion) const;

    Interactuable(const Interactuable&) = delete;
    Interactuable& operator=(const Interactuable&) = delete;

    virtual ~Interactuable() = default;
};

#endif
