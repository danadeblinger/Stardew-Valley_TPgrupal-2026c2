#ifndef JUGADOR_H
#define JUGADOR_H

#include "common/common_dtos.h" 
#include "personaje.h"
#include "inventario.h"
#include <string>

class Jugador: public Personaje {
private:
    std::string nombre;
    uint32_t oro;
    Inventario inventario;
    

public:
    Jugador(uint32_t id, Posicion posicion, float velocidad, const std::string& nombre);

    const std::string& get_nombre() const;
    uint32_t get_oro() const;


    bool retirar_objeto(uint8_t casillero, uint8_t cantidad, Casillero& casillero_a_retirar);
    bool tiene_lugar_para_objeto(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const;
    bool guardar_objeto(TipoObjeto objeto, Calidad calidad, uint8_t cantidad);


    Posicion mover(float delta_time) override;
    JugadorDTO get_jugador_dto() const;
    InventarioDTO get_inventario_dto() const;

    
};

#endif
