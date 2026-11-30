#include "nivel_caverna.h"

#include <algorithm>
#include <cstddef>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/mapas/caverna/generador_nivel.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

NivelCaverna::NivelCaverna(MundoMapa& mundo, const Mapa& mapa, const ConfiguracionJuego& config,
                           RNG& rng, ObjetosMundo& objetos, ObjetosFijos& objetos_fijos,
                           Minerales& minerales, Trampas& trampas, GestorCombate& combate,
                           GestorItemsSuelo& items_suelo):
        mundo(mundo),
        mapa(mapa),
        config(config),
        rng(rng),
        objetos(objetos),
        objetos_fijos(objetos_fijos),
        minerales(minerales),
        trampas(trampas),
        combate(combate),
        items_suelo(items_suelo),
        nivel_actual(NIVEL_INICIAL_CAVERNA),
        habia_jugadores(false),
        subir_nivel_pendiente(false) {}

void NivelCaverna::instanciar(const NivelGenerado& nivel) {
    for (const SpawnEnemigo& spawn: nivel.enemigos) {
        combate.crear_enemigo(spawn);
    }
    for (const SpawnTrampa& spawn: nivel.trampas) {
        trampas.agregar(spawn, config.get_trampas());
    }
    const ConfigCofres& cfg_cofres = config.get_cofres();
    for (const SpawnCofre& spawn: nivel.cofres) {
        const uint32_t oro = static_cast<uint32_t>(
                rng.obtener_entre(static_cast<int>(cfg_cofres.oro_minimo),
                                  static_cast<int>(cfg_cofres.oro_maximo)));
        objetos_fijos.agregar_cofre_mazmorra(spawn, oro);
    }
    for (const SpawnMineral& spawn: nivel.minerales) {
        minerales.agregar(spawn);
    }
}

void NivelCaverna::inicializar() {
    if (mapa.es_caverna()) {
        cargar();
    } else {
        instanciar(NivelGenerado{mapa.get_spawns_enemigos(), mapa.get_spawns_trampas(),
                                 mapa.get_spawns_cofres(), mapa.get_spawns_minerales()});
    }
}

void NivelCaverna::cargar() {
    vaciar();
    GeneradorNivel generador(mapa);
    instanciar(generador.generar(nivel_actual));
    combate.cargar_nivel();
}

void NivelCaverna::vaciar() {
    combate.limpiar();
    items_suelo.limpiar();
    objetos.limpiar();
    objetos_fijos.limpiar_mazmorra();
    minerales.limpiar();
    trampas.limpiar();
}

void NivelCaverna::reiniciar() {
    nivel_actual = NIVEL_INICIAL_CAVERNA;
    combate.reiniciar_caverna();
    cargar();
}

void NivelCaverna::subir(std::unordered_map<uint32_t, Jugador>& jugadores,
                         ResultadoAccionCliente& resultado) {
    combate.subir_nivel();
    ++nivel_actual;
    cargar();
    std::size_t indice = 0;

    const std::string& nombre_mapa = mundo.get_nombre();
    for (auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre_mapa) {
            continue;
        }
        const Posicion llegada = mapa.get_aparicion(indice % mapa.cantidad_de_apariciones());
        jugador.mover_a(llegada);
        mundo.presentar_a(jugador.get_id(), llegada, resultado);
        ++indice;
    }

    resultado.a_mapa(nombre_mapa,
                     MensajeChat{TipoChat::SISTEMA, EMISOR_CAVERNA,
                                 MSG_SUBIDA_NIVEL + std::to_string(nivel_actual)});
}

bool NivelCaverna::hay_jugadores_en_mapa(
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    const std::string& nombre_mapa = mundo.get_nombre();
    return std::any_of(jugadores.begin(), jugadores.end(), [&nombre_mapa](const auto& entrada) {
        return entrada.second.get_mapa() == nombre_mapa;
    });
}

void NivelCaverna::resolver(std::unordered_map<uint32_t, Jugador>& jugadores,
                            ResultadoAccionCliente& resultado) {
    if (!mapa.es_caverna()) {
        return;
    }

    const bool hay_jugadores = hay_jugadores_en_mapa(jugadores);
    if (habia_jugadores && !hay_jugadores) {
        reiniciar();
    } else if (subir_nivel_pendiente) {
        subir(jugadores, resultado);
    }

    habia_jugadores = hay_jugadores;
    subir_nivel_pendiente = false;
}

bool NivelCaverna::solicitar_subida() {
    if (!mapa.es_caverna() || nivel_actual >= NIVELES_CAVERNA) {
        return false;
    }
    subir_nivel_pendiente = true;
    return true;
}

uint32_t NivelCaverna::get_nivel_actual() const { return nivel_actual; }
