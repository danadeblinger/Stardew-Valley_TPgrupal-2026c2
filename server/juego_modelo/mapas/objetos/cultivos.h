#ifndef CULTIVOS_H
#define CULTIVOS_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "server/juego_modelo/interactuables/cultivo.h"
#include "server/juego_modelo/mapas/objetos/objetos_mundo.h"
#include "server/juego_modelo/utiles/registro_objetos.h"
#include "server/persistencia/datos_persistencia.h"
class Cultivos: public Clickeable, public Trabajable {
private:
    const std::string& nombre_mapa;
    ObjetosMundo& objetos;
    uint32_t siguiente_id;
    const RegistroObjetos& registro;
    std::unordered_map<uint32_t, Cultivo> cultivos;

    void eliminar_si_cosechado(uint32_t id, ResultadoAccionCliente& resultado);
    void actualizar_objeto_mundo(uint32_t id, const Cultivo& cultivo);

public:
    Cultivos(const std::string& nombre_mapa, ObjetosMundo& objetos,
             const RegistroObjetos& registro);

    uint32_t agregar(const Hitbox& zona, const Cultivo& cultivo);
    void cargar(const DataCultivo& data);

    void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) override;
    bool trabajar(uint32_t id, TipoObjeto herramienta, Jugador& jugador,
                  ResultadoAccionCliente& resultado) override;
    bool responde_a(uint32_t id, TipoObjeto herramienta) const override;
    void actualizar(float dt, ResultadoAccionCliente& resultado);
    void al_terminar_dia();
    void cuidar_todos(Jugador& jugador, ResultadoAccionCliente& resultado);
    std::vector<DataCultivo> obtener_datos() const;
};

#endif
