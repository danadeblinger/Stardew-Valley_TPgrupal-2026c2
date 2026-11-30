#ifndef GESTOR_CENTRO_COMUNITARIO_H
#define GESTOR_CENTRO_COMUNITARIO_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/common_constantes.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/gestores/gestor_mundos.h"
#include "server/juego_modelo/progreso/centro_comunitario.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/registro_objetos.h"
#include "server/persistencia/datos_persistencia.h"

class GestorCentroComunitario {
private:
    CentroComunitario centro_comunitario;
    GestorMundos& gestor_mundos;
    const RegistroObjetos& registro_objetos;
    bool beneficio_dinero_pendiente = false;

    std::optional<IdSet> buscar_set_de(Jugador& jugador, ResultadoAccionCliente& resultado);
    uint32_t donar_al_set(Jugador& jugador, IdSet id_set, const std::string& item,
                          uint32_t cantidad);

    void entregar_premio(IdSet id_set, Jugador& jugador, ResultadoAccionCliente& resultado);
    void premiar_semillas(Jugador& jugador);
    void premiar_animales(Jugador& jugador);
    void entregar_animales(Jugador& jugador, TipoObjeto especie, uint8_t cantidad);

public:
    GestorCentroComunitario(GestorMundos& gestor_mundos, const RegistroObjetos& registro_objetos);

    bool cargar_datos(const std::vector<DataSetComunitario>& sets);
    std::vector<DataSetComunitario> obtener_datos() const;

    void consultar_set(Jugador& jugador, ResultadoAccionCliente& resultado);
    void agregar_a_set(Jugador& jugador, const std::string& item, uint16_t cantidad,
                       std::unordered_map<uint32_t, Jugador>& jugadores,
                       ResultadoAccionCliente& resultado);

    bool esta_completo(IdSet id_set) const;
    void completar(IdSet id_set, std::unordered_map<uint32_t, Jugador>& jugadores,
                   ResultadoAccionCliente& resultado);
    void completar_todos(std::unordered_map<uint32_t, Jugador>& jugadores,
                         ResultadoAccionCliente& resultado);

    void premiar_set_completado(IdSet id_set, std::unordered_map<uint32_t, Jugador>& jugadores,
                                ResultadoAccionCliente& resultado);
    void procesar_avances_pelea(std::unordered_map<uint32_t, Jugador>& jugadores,
                                ResultadoAccionCliente& resultado);
    bool al_empezar_nuevo_dia();

    GestorCentroComunitario(const GestorCentroComunitario&) = delete;
    GestorCentroComunitario& operator=(const GestorCentroComunitario&) = delete;
};

#endif
