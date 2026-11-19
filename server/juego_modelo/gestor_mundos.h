#ifndef GESTOR_MUNDOS_H
#define GESTOR_MUNDOS_H

#include <unordered_map>

#include <string>


#include "server/juego_modelo/mapas/mundo_mapa.h"
#include "server/juego_modelo/gestor_mapas.h"
#include "server/juego_modelo/registro_objetos.h"

class GestorMundos {
private:
    const GestorMapas& gestor_mapas; 
    std::unordered_map<std::string, MundoMapa> mapas_activos;
        void aplicar_cambio_de_mapa(const CambioPortalPendiente& cambio,
            std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado);

public:
    GestorMundos(const GestorMapas& gestor_mapas, const ConfiguracionJuego& config,
        const RegistroObjetos& registro);

    void actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,  ResultadoAccionCliente& resultado);
    
    const MundoMapa* get_mundo(const std::string& nombre_mapa) const;
    MundoMapa* get_mundo(const std::string& nombre_mapa);
    std::vector<std::string> nombres_mapas() const;
    void procesar_fin_de_dia(ResultadoAccionCliente& resultado);

    GestorMundos(const GestorMundos&) = delete;                 
    GestorMundos& operator=(const GestorMundos&) = delete;
};


#endif