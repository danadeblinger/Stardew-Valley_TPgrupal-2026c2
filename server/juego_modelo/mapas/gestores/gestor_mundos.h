#ifndef GESTOR_MUNDOS_H
#define GESTOR_MUNDOS_H

#include <unordered_map>

#include <string>


#include "server/juego_modelo/mapas/mundo_mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_mapas.h"
#include "server/juego_modelo/utiles/registro_objetos.h"
#include "server/persistencia/datos_persistencia.h"

class GestorMundos {
private:
    const GestorMapas& gestor_mapas;
    const ConfiguracionJuego& config;
    const RegistroObjetos& registro;

    std::unordered_map<std::string, MundoMapa> mapas_activos;
    
    
    void aplicar_cambio_de_mapa(const CambioPortalPendiente& cambio,std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado);

public:
    GestorMundos(const GestorMapas& gestor_mapas, const ConfiguracionJuego& config, const RegistroObjetos& registro,  const std::vector<DataMapa>& datos_mapa);

    void actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,  ResultadoAccionCliente& resultado);
    
    void procesar_fin_de_dia();

    Posicion asignar_cama_a_jugador(const std::string& duenio, ResultadoAccionCliente& resultado);
    const MundoMapa* get_mundo(const std::string& nombre_mapa) const;
    MundoMapa* get_mundo(const std::string& nombre_mapa);
    std::vector<std::string> nombres_mapas() const;
    
    const ObjetoMundo* objeto_al_alcance(Jugador& jugador) const;

    std::vector<DataMapa> obtener_datos_mapas() const;

    std::vector<AvancePelea> recoger_avances_pelea();

    GestorMundos(const GestorMundos&) = delete;                 
    GestorMundos& operator=(const GestorMundos&) = delete;
};


#endif