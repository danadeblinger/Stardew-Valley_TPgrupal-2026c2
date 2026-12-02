#ifndef COFRES_H
#define COFRES_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "server/juego_modelo/interactuables/cofre.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"
#include "server/persistencia/datos_persistencia.h"

class Cofres: public Clickeable {
private:
    ObjetosMundo& objetos;
    uint32_t siguiente_id;
    std::unordered_map<uint32_t, Cofre> cofres;

    Cofre* buscar_al_alcance(uint32_t id, const Jugador& jugador,
                             ResultadoAccionCliente& resultado);
    void cargar(const Hitbox& hitbox, const DataCofre& data);

public:
    explicit Cofres(ObjetosMundo& objetos);

    uint32_t agregar(const Hitbox& hitbox, const std::string& duenio);

    void cargar_cofres(const std::vector<DataCofre>& datos);

    void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void depositar(uint32_t id, Jugador& jugador, uint8_t casillero, uint8_t cantidad,
                   ResultadoAccionCliente& resultado);
    void retirar_a(uint32_t id, Jugador& jugador, uint8_t casillero, uint8_t cantidad,
                   ResultadoAccionCliente& resultado);

    std::vector<DataCofre> obtener_datos() const;
};

#endif
