#ifndef COFRE_H
#define COFRE_H

#include <cstdint>
#include <string>

#include "server/juego_modelo/inventario.h"
#include "server/juego_modelo/jugador.h"
#include "server/persistencia/datos_persistencia.h"


#include "interactuable.h"


class Cofre: public Interactuable {
private:
    std::string nombre_duenio;
    Inventario inventario_cofre;

public:
    Cofre(uint32_t id, const Hitbox& hitbox, const std::string& nombre_duenio);

    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;

    void recibir_deposito(Jugador& jugador, uint8_t casillero, uint8_t cantidad,
        ResultadoAccionCliente& resultado) override;

    void entregar_retiro(Jugador& jugador, uint8_t casillero, uint8_t cantidad,
        ResultadoAccionCliente& resultado) override;

    bool guardar(const std::string& nombre_jugador, TipoObjeto objeto, Calidad calidad,
                 uint8_t cantidad);
    std::optional<Casillero> retirar(const std::string& nombre_jugador, uint8_t indice,
                                     uint8_t cantidad);
    bool pertenece_a(const std::string& nombre_jugador) const;
    CofreDTO get_dto() const;

    DataCofre obtener_data() const;
    void cargar_data(const DataCofre& data);

    TipoObjeto get_tipo_para_cliente() const override;
};

#endif
