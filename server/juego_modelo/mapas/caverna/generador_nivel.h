#ifndef GENERADOR_NIVEL_H
#define GENERADOR_NIVEL_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "common/posicion.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/mapas/caverna/nivel_generado.h"
#include "server/juego_modelo/mapas/estructura/mapa.h"
#include "server/juego_modelo/utiles/RNG.h"

// Reparte enemigos, trampas, cofres y minerales en un nivel de la caverna
class GeneradorNivel {
private:
    const Mapa& mapa;
    RNG rng;
    std::vector<Posicion> baldosas_libres;
    std::vector<Posicion> baldosas_junto_a_pared_lateral;
    std::vector<Hitbox> zonas_seguras;  // donde no se pone nada (entrada y escalera)
    std::vector<Hitbox> ocupados;

    std::uint32_t proximo_grupo_orcos;

    void buscar_baldosas();
    void armar_zonas_seguras();
    bool es_baldosa_libre(uint16_t x, uint16_t y) const;
    bool tiene_pared_lateral(uint16_t x, uint16_t y) const;

    Hitbox zona_alrededor(const Posicion& centro, int radio_tiles) const;
    Hitbox con_margen(const Posicion& posicion, float ancho, float alto) const;

    bool entra(const Hitbox& hitbox) const;

    std::optional<Posicion> elegir_posicion(const std::vector<Posicion>& baldosas, float ancho,
                                            float alto);
    std::optional<Posicion> reservar_baldosa(const std::vector<Posicion>& baldosas);
    std::vector<Posicion> completar_grupo(const Posicion& centro, float ancho, float alto,
                                          std::size_t cantidad) const;
    std::vector<Posicion> reservar_grupo(float ancho, float alto, std::size_t cantidad);

    void agregar_enemigos(NivelGenerado& nivel, TipoEnemigo tipo, float ancho, float alto,
                          std::size_t cantidad, std::uint32_t grupo = SIN_GRUPO);
    void generar_esqueletos(NivelGenerado& nivel);
    void generar_orcos(NivelGenerado& nivel, std::uint32_t numero_nivel);
    void generar_vampiros(NivelGenerado& nivel, std::uint32_t numero_nivel);
    void generar_calaveras(NivelGenerado& nivel);
    void generar_trampas(NivelGenerado& nivel);
    void colocar_trampas(NivelGenerado& nivel, TipoObjeto tipo,
                         const std::vector<Posicion>& baldosas, int cantidad);
    void generar_cofres(NivelGenerado& nivel);
    void generar_minerales(NivelGenerado& nivel, std::uint32_t numero_nivel);
    void colocar_minerales(NivelGenerado& nivel, TipoObjeto tipo, int cantidad);

    bool es_pared(int x, int y) const;
    Direccion orientacion_contra_pared(const Posicion& posicion) const;
    Direccion orientacion_de_trampa(TipoObjeto tipo, const Posicion& posicion) const;

    bool tiene_suelo_bajo(const Hitbox& hitbox) const;
    bool lejos_de_paredes(const Posicion& posicion, float ancho, float alto) const;

public:
    explicit GeneradorNivel(const Mapa& mapa);

    GeneradorNivel(const GeneradorNivel&) = delete;
    GeneradorNivel& operator=(const GeneradorNivel&) = delete;

    NivelGenerado generar(std::uint32_t numero_nivel);
};

#endif
