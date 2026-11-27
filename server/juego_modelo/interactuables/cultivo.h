#ifndef CULTIVO_H
#define CULTIVO_H

#include <cstdint>

#include "common/common_constantes.h"
#include "server/persistencia/datos_persistencia.h"

#include "interactuable.h"


class Cultivo: public Interactuable {
private:
    TipoObjeto tipo_fruto;

    uint8_t dias_crecimiento;
    uint8_t dias_totales;
    uint8_t riegos_actuales;
    uint8_t riegos_por_dia;

    bool tolera_saltear_riego;
    bool es_recosechable;
    uint8_t dias_recosecha_extra;
    uint8_t dias_desde_ultima_cosecha;
    bool salto_riego_ayer;

    uint8_t dias_retraso_riego;
    uint8_t dias_listo_sin_cosechar;
    Calidad calidad_actual;

    bool cosechado;

    float tiempo_sin_regar;
    float tiempo_listo_sin_cosechar;
    bool aviso_riego_enviado;

    Calidad calcular_calidad_final();
    Calidad calidad_segun_tirada(int puntos, int tirada) const;

public:
    Cultivo(uint32_t id, const Hitbox& hitbox, TipoObjeto fruto,
            uint8_t dias_totales, uint8_t riegos_requeridos, bool tolera_riego = false,
            bool recosechable = false, uint8_t dias_recosecha = 0);


    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void al_terminar_dia(ResultadoAccionCliente& resultado) override;
    void actualizar(float delta_time, MundoMapa& mundo, const std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado) override;
    bool debe_ser_eliminado() const override;

    bool regar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    bool necesita_riego() const;
    bool esta_listo() const;
    bool responde_a_herramienta(TipoObjeto herramienta) const override;
    void cuidar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    EstadoObjeto get_estado() const override;

    void cargar_data(const DataCultivo& data);
    DataCultivo obtener_data() const;
};

#endif
