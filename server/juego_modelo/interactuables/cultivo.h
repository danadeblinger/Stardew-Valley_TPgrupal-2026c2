#ifndef CULTIVO_H
#define CULTIVO_H

#include <cstdint>

#include "common/common_constantes.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/registro_objetos.h"
#include "server/persistencia/datos_persistencia.h"


class Cultivo {
private:
    TipoObjeto tipo_fruto;

    uint8_t dias_crecimiento;
    uint8_t dias_totales;
    uint8_t riegos_actuales;
    uint8_t riegos_por_dia;

    bool tolera_saltear_riego;
    bool es_recosechable;
    uint8_t dias_recosecha_extra;
    bool salto_riego_ayer;

    uint8_t dias_retraso_riego;
    uint8_t dias_listo_sin_cosechar;

    bool cosechado;

    float tiempo_sin_regar;
    float tiempo_listo_sin_cosechar;
    bool aviso_riego_enviado;

    Calidad calcular_calidad_final();
    Calidad calidad_segun_tirada(int puntos, int tirada) const;
    const char* nombre_calidad(Calidad calidad) const;

public:
    Cultivo(TipoObjeto fruto, uint8_t dias_totales, uint8_t riegos_requeridos,
            bool tolera_riego = false, bool recosechable = false, uint8_t dias_recosecha = 0);

    TipoObjeto get_fruto() const;
    bool necesita_riego() const;
    bool esta_listo() const;
    bool debe_ser_eliminado() const;
    EstadoObjeto get_estado() const;

    bool regar(uint32_t id, const Jugador& jugador, ResultadoAccionCliente& resultado);
    void cosechar(uint32_t id, Jugador& jugador, const RegistroObjetos& registro,
                  ResultadoAccionCliente& resultado);

    void cuidar(uint32_t id, const Jugador& jugador, ResultadoAccionCliente& resultado);
    void al_terminar_dia();
    void actualizar(uint32_t id, float dt, ResultadoAccionCliente& resultado);

    void cargar_data(const DataCultivo& data);
    DataCultivo obtener_data(const Hitbox& hitbox) const;
};

#endif
