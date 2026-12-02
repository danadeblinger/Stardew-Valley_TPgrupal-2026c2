#include "generador_nivel.h"

#include <algorithm>
#include <cmath>

#include "common/common_constantes.h"

GeneradorNivel::GeneradorNivel(const Mapa& mapa):
        mapa(mapa), proximo_grupo_orcos(PRIMER_ID_GRUPO_ORCOS) {
    buscar_baldosas();
    armar_zonas_seguras();
}

bool GeneradorNivel::es_baldosa_libre(uint16_t x, uint16_t y) const {
    const Tile& tile = mapa.get_tile(x, y);
    return tile.id_suelo != 0 && !tile.colision && tile.id_decoracion == 0;
}

bool GeneradorNivel::es_pared(int x, int y) const {
    const bool dentro = x >= 0 && y >= 0 && x < mapa.get_ancho_tiles() && y < mapa.get_alto_tiles();
    return dentro && mapa.get_tile(static_cast<uint16_t>(x), static_cast<uint16_t>(y)).colision;
}

// Los lanzallamas solo van en paredes de los costados
bool GeneradorNivel::tiene_pared_lateral(uint16_t x, uint16_t y) const {
    return es_pared(x - 1, y) || es_pared(x + 1, y);
}

// El lanzallamas dispara hacia el lado contrario a la pared en la que esta apoyado
Direccion GeneradorNivel::orientacion_contra_pared(const Posicion& posicion) const {
    const int x = static_cast<int>(posicion.get_x()) / TAMANIO_TILE;
    const int y = static_cast<int>(posicion.get_y()) / TAMANIO_TILE;
    if (es_pared(x - 1, y)) {
        return Direccion::DERECHA;
    }
    return Direccion::IZQUIERDA;  // la pared esta a la derecha
}

Direccion GeneradorNivel::orientacion_de_trampa(TipoObjeto tipo, const Posicion& posicion) const {
    if (tipo == TipoObjeto::TRAMPA_LANZALLAMAS) {
        return orientacion_contra_pared(posicion);
    }
    return Direccion::ARRIBA;
}

void GeneradorNivel::buscar_baldosas() {
    for (uint16_t y = 0; y < mapa.get_alto_tiles(); ++y) {
        for (uint16_t x = 0; x < mapa.get_ancho_tiles(); ++x) {
            if (!es_baldosa_libre(x, y)) {
                continue;
            }
            const Posicion posicion(x * TAMANIO_TILE, y * TAMANIO_TILE);
            baldosas_libres.push_back(posicion);
            if (tiene_pared_lateral(x, y)) {
                baldosas_junto_a_pared_lateral.push_back(posicion);
            }
        }
    }
}

Hitbox GeneradorNivel::zona_alrededor(const Posicion& centro, int radio_tiles) const {
    const float radio = static_cast<float>(radio_tiles * TAMANIO_TILE);
    const float lado = 2 * radio + TAMANIO_TILE;
    return Hitbox(Posicion(centro.get_x() - radio, centro.get_y() - radio), lado, lado);
}

void GeneradorNivel::armar_zonas_seguras() {
    for (std::size_t i = 0; i < mapa.cantidad_de_apariciones(); ++i) {
        zonas_seguras.push_back(zona_alrededor(mapa.get_aparicion(i), RADIO_ZONA_SEGURA_TILES));
    }
    const std::optional<Hitbox> escalera = mapa.get_zona_escalera();
    if (escalera) {
        zonas_seguras.push_back(
                zona_alrededor(escalera->get_posicion(), RADIO_ZONA_ESCALERA_TILES));
    }
}

Hitbox GeneradorNivel::con_margen(const Posicion& posicion, float ancho, float alto) const {
    return Hitbox(Posicion(posicion.get_x() - MARGEN_ENTRE_ENTIDADES,
                           posicion.get_y() - MARGEN_ENTRE_ENTIDADES),
                  ancho + 2 * MARGEN_ENTRE_ENTIDADES, alto + 2 * MARGEN_ENTRE_ENTIDADES);
}

// Todos los tiles que toca la hitbox tienen que tener suelo
bool GeneradorNivel::tiene_suelo_bajo(const Hitbox& hitbox) const {
    const Posicion& posicion = hitbox.get_posicion();
    const int tile_x_inicial = static_cast<int>(posicion.get_x()) / TAMANIO_TILE;
    const int tile_y_inicial = static_cast<int>(posicion.get_y()) / TAMANIO_TILE;
    const int tile_x_final =
            static_cast<int>(std::ceil((posicion.get_x() + hitbox.get_ancho()) / TAMANIO_TILE)) - 1;
    const int tile_y_final =
            static_cast<int>(std::ceil((posicion.get_y() + hitbox.get_alto()) / TAMANIO_TILE)) - 1;
    for (int tile_y = tile_y_inicial; tile_y <= tile_y_final; ++tile_y) {
        for (int tile_x = tile_x_inicial; tile_x <= tile_x_final; ++tile_x) {
            if (mapa.get_tile(static_cast<uint16_t>(tile_x), static_cast<uint16_t>(tile_y))
                        .id_suelo == 0) {
                return false;
            }
        }
    }
    return true;
}

bool GeneradorNivel::entra(const Hitbox& hitbox) const {
    const auto choca = [&hitbox](const Hitbox& otra) { return hitbox.colisiona_con(otra); };
    return mapa.puede_ocupar(hitbox) && tiene_suelo_bajo(hitbox) &&
           std::none_of(zonas_seguras.begin(), zonas_seguras.end(), choca) &&
           std::none_of(ocupados.begin(), ocupados.end(), choca);
}

// Para que el enemigo no nazca pegado a la pared
bool GeneradorNivel::lejos_de_paredes(const Posicion& posicion, float ancho, float alto) const {
    const Hitbox con_aire(Posicion(posicion.get_x() - MARGEN_CONTRA_PARED,
                                   posicion.get_y() - MARGEN_CONTRA_PARED),
                          ancho + 2 * MARGEN_CONTRA_PARED, alto + 2 * MARGEN_CONTRA_PARED);
    return mapa.puede_ocupar(con_aire) && tiene_suelo_bajo(con_aire);
}

std::optional<Posicion> GeneradorNivel::elegir_posicion(const std::vector<Posicion>& baldosas,
                                                        float ancho, float alto) {
    if (baldosas.empty()) {
        return std::nullopt;
    }
    const int ultimo = static_cast<int>(baldosas.size()) - 1;
    for (int intento = 0; intento < INTENTOS_COLOCACION; ++intento) {
        const Posicion candidata = baldosas[static_cast<std::size_t>(rng.obtener_entre(0, ultimo))];
        if (entra(Hitbox(candidata, ancho, alto))) {
            return candidata;
        }
    }
    return std::nullopt;
}

std::optional<Posicion> GeneradorNivel::reservar_baldosa(const std::vector<Posicion>& baldosas) {
    const std::optional<Posicion> posicion = elegir_posicion(baldosas, TAMANIO_TILE, TAMANIO_TILE);
    if (posicion) {
        ocupados.push_back(con_margen(*posicion, TAMANIO_TILE, TAMANIO_TILE));
    }
    return posicion;
}

// Arma un grupo alrededor de un centro
std::vector<Posicion> GeneradorNivel::completar_grupo(const Posicion& centro, float ancho,
                                                      float alto, std::size_t cantidad) const {
    std::vector<Posicion> grupo{centro};
    for (std::size_t i = 0; i < VECINOS_GRUPO.size() && grupo.size() < cantidad; ++i) {
        const Posicion candidata(centro.get_x() + VECINOS_GRUPO[i].first * SEPARACION_GRUPO,
                                 centro.get_y() + VECINOS_GRUPO[i].second * SEPARACION_GRUPO);
        if (entra(Hitbox(candidata, ancho, alto)) && lejos_de_paredes(candidata, ancho, alto)) {
            grupo.push_back(candidata);
        }
    }
    return grupo;
}

// Devuelve un grupo completo o uno vacio si no encontro lugar
std::vector<Posicion> GeneradorNivel::reservar_grupo(float ancho, float alto,
                                                     std::size_t cantidad) {
    for (int intento = 0; intento < INTENTOS_COLOCACION; ++intento) {
        const std::optional<Posicion> centro = elegir_posicion(baldosas_libres, ancho, alto);
        if (!centro) {
            return {};
        }
        if (!lejos_de_paredes(*centro, ancho, alto)) {
            continue;
        }
        std::vector<Posicion> grupo = completar_grupo(*centro, ancho, alto, cantidad);
        if (grupo.size() == cantidad) {
            for (const Posicion& miembro: grupo) {
                // cppcheck-suppress useStlAlgorithm
                ocupados.push_back(con_margen(miembro, ancho, alto));
            }
            return grupo;
        }
    }
    return {};
}

void GeneradorNivel::agregar_enemigos(NivelGenerado& nivel, TipoEnemigo tipo, float ancho,
                                      float alto, std::size_t cantidad, std::uint32_t grupo) {

    for (const Posicion& posicion: reservar_grupo(ancho, alto, cantidad)) {
        nivel.enemigos.push_back(
                SpawnEnemigo{tipo, TipoLlama::AZUL, posicion, std::nullopt, grupo});
    }
}

void GeneradorNivel::generar_esqueletos(NivelGenerado& nivel) {
    const int cantidad = rng.obtener_entre(ESQUELETOS_MIN, ESQUELETOS_MAX);
    for (int i = 0; i < cantidad; ++i) {
        agregar_enemigos(nivel, TipoEnemigo::ESQUELETO, ANCHO_HITBOX_ESQUELETO,
                         ALTO_HITBOX_ESQUELETO, 1);
    }
}

void GeneradorNivel::generar_orcos(NivelGenerado& nivel, std::uint32_t numero_nivel) {

    const int maximo =
            std::max(GRUPOS_ORCOS_MIN,
                     std::min(GRUPOS_ORCOS_MAX,
                              1 + static_cast<int>(numero_nivel / NIVELES_POR_GRUPO_EXTRA)));
    const int grupos = rng.obtener_entre(GRUPOS_ORCOS_MIN, maximo);
    for (int i = 0; i < grupos; ++i) {
        const int cantidad = rng.obtener_entre(ORCOS_POR_GRUPO_MIN, ORCOS_POR_GRUPO_MAX);
        agregar_enemigos(nivel, TipoEnemigo::ORCO, ANCHO_HITBOX_ORCO, ALTO_HITBOX_ORCO,
                         static_cast<std::size_t>(cantidad), proximo_grupo_orcos++);
    }
}

// La vampira nace en el primer lugar y el vampiro en el segundo
void GeneradorNivel::generar_vampiros(NivelGenerado& nivel, std::uint32_t numero_nivel) {
    if (numero_nivel < NIVEL_MINIMO_VAMPIROS) {
        return;
    }
    const int parejas = rng.obtener_entre(PAREJAS_VAMPIROS_MIN, PAREJAS_VAMPIROS_MAX);
    for (int i = 0; i < parejas; ++i) {
        const std::vector<Posicion> pareja =
                reservar_grupo(ANCHO_HITBOX_VAMPIRO, ALTO_HITBOX_VAMPIRO, CANTIDAD_PAREJA_VAMPIROS);
        if (pareja.size() == CANTIDAD_PAREJA_VAMPIROS) {
            nivel.enemigos.push_back(
                    SpawnEnemigo{TipoEnemigo::VAMPIRO, TipoLlama::AZUL, pareja[0], pareja[1]});
        }
    }
}

void GeneradorNivel::generar_calaveras(NivelGenerado& nivel) {
    for (int i = 0; i < CALAVERAS_POR_NIVEL; ++i) {
        const TipoLlama llama = rng.evaluar_probabilidad(PROBABILIDAD_CALAVERA_VERDE) ?
                                        TipoLlama::VERDE :
                                        TipoLlama::AZUL;
        for (const Posicion& posicion:
             reservar_grupo(ANCHO_HITBOX_CALAVERA, ALTO_HITBOX_CALAVERA, 1)) {
            nivel.enemigos.push_back(
                    SpawnEnemigo{TipoEnemigo::CALAVERA, llama, posicion, std::nullopt});
        }
    }
}

void GeneradorNivel::colocar_trampas(NivelGenerado& nivel, TipoObjeto tipo,
                                     const std::vector<Posicion>& baldosas, int cantidad) {
    for (int i = 0; i < cantidad; ++i) {
        const std::optional<Posicion> posicion = reservar_baldosa(baldosas);
        if (posicion) {
            nivel.trampas.push_back(
                    SpawnTrampa{tipo, *posicion, orientacion_de_trampa(tipo, *posicion)});
        }
    }
}

void GeneradorNivel::generar_trampas(NivelGenerado& nivel) {
    colocar_trampas(nivel, TipoObjeto::TRAMPA_PINCHES, baldosas_libres,
                    rng.obtener_entre(PINCHES_MIN, PINCHES_MAX));
    colocar_trampas(nivel, TipoObjeto::TRAMPA_LANZALLAMAS, baldosas_junto_a_pared_lateral,
                    rng.obtener_entre(LANZALLAMAS_MIN, LANZALLAMAS_MAX));
}

void GeneradorNivel::generar_cofres(NivelGenerado& nivel) {
    const int cantidad = rng.obtener_entre(COFRES_ORO_MIN, COFRES_ORO_MAX);
    for (int i = 0; i < cantidad; ++i) {
        const std::optional<Posicion> posicion = reservar_baldosa(baldosas_libres);
        if (posicion) {
            nivel.cofres.push_back(SpawnCofre{*posicion});
        }
    }
}

void GeneradorNivel::colocar_minerales(NivelGenerado& nivel, TipoObjeto tipo, int cantidad) {
    for (int i = 0; i < cantidad; ++i) {
        const std::optional<Posicion> posicion = reservar_baldosa(baldosas_libres);
        if (posicion) {
            nivel.minerales.push_back(SpawnMineral{tipo, *posicion});
        }
    }
}

void GeneradorNivel::generar_minerales(NivelGenerado& nivel, std::uint32_t numero_nivel) {
    colocar_minerales(nivel, TipoObjeto::CARBON, rng.obtener_entre(CARBON_MIN, CARBON_MAX));
    colocar_minerales(nivel, TipoObjeto::LAPISLAZULI,
                      rng.obtener_entre(LAPISLAZULI_MIN, LAPISLAZULI_MAX));
    colocar_minerales(nivel, TipoObjeto::PLATA, rng.obtener_entre(PLATA_MIN, PLATA_MAX));

    if (numero_nivel >= NIVEL_MINIMO_ORO) {
        colocar_minerales(nivel, TipoObjeto::ORO, rng.obtener_entre(ORO_MIN, ORO_MAX));
    }
}

NivelGenerado GeneradorNivel::generar(std::uint32_t numero_nivel) {
    NivelGenerado nivel;
    ocupados.clear();
    proximo_grupo_orcos = PRIMER_ID_GRUPO_ORCOS;
    generar_orcos(nivel, numero_nivel);
    generar_vampiros(nivel, numero_nivel);
    generar_esqueletos(nivel);
    generar_calaveras(nivel);
    generar_trampas(nivel);
    generar_cofres(nivel);
    generar_minerales(nivel, numero_nivel);
    return nivel;
}
