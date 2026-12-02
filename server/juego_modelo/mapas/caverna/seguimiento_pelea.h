#ifndef SEGUIMIENTO_PELEA_H
#define SEGUIMIENTO_PELEA_H

#include <cstdint>
#include <map>
#include <set>
#include <vector>

#include "server/juego_modelo/entidades/enemigos/enemigo.h"

#include "avance_pelea.h"

class SeguimientoPelea {
private:
    uint32_t racha_esqueletos;
    uint32_t ultima_sala_esqueleto;
    bool sala_con_calavera;
    bool danio_recibido_en_sala;

    std::vector<AvancePelea> avances_pendientes;
    std::map<uint32_t, uint32_t> orcos_caidos_por_grupo;
    std::map<uint32_t, std::set<uint32_t>> vampiros_caidos_por_pareja;

    void registrar_esqueleto(uint32_t nivel_actual);
    void registrar_vampiro(const Enemigo& vampiro);
    void registrar_orco(const Enemigo& orco);

public:
    SeguimientoPelea();

    void al_cargar_nivel(bool hay_calavera);
    void al_reiniciar_caverna();
    void al_subir_nivel();
    void registrar_danio_recibido();
    void registrar_baja(const Enemigo& enemigo, uint32_t nivel_actual);

    std::vector<AvancePelea> recoger_avances();
};

#endif
