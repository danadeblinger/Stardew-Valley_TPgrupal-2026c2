#ifndef MAPA_MODELO_H
#define MAPA_MODELO_H

#include <array>
#include <functional>
#include <string>
#include <vector>

#include "common/parser_toml.h"
#include "definiciones_de_mapa.h"

using AvisoTile = std::function<void(Capa, int, int)>;
using AvisoSimple = std::function<void()>;

class MapaModelo {
private:
    ParserToml parser;

    std::string nombre;  //es el nombre del archivo y el que va dentro del toml
    int tipo = 0;
    int ancho = 0;
    int alto = 0;
    std::array<matriz, CANTIDAD_CAPAS> tiles;  //se indexa con static_cast<size_t>(capa)
    std::vector<Aparicion> apariciones;
    std::vector<Portal> portales;
    std::vector<Enemigo> enemigos;
    std::vector<Trampa> trampas;
    std::vector<CofreOro> cofres_oro;
    std::vector<Mineral> minerales;
    std::vector<NPC> npcs;
    std::vector<Cama> camas;
    std::vector<SetComunitario> sets_comunitarios;
    bool modificado = false;

    //observer
    std::vector<AvisoTile> avisos_tile;
    std::vector<AvisoSimple> avisos_mapa_reemplazado;
    std::vector<AvisoSimple> avisos_elementos;

    static void validar_tamanio(int ancho, int alto);
    static void validar_nombre(const std::string& nombre);

    void avisar_tile(Capa capa, int x, int y) const;
    void avisar_mapa_reemplazado() const;
    void avisar_elementos_cambiados() const;

public:
    MapaModelo() = default;
    MapaModelo(const MapaModelo&) = delete;
    MapaModelo& operator=(const MapaModelo&) = delete;

    // ===== Observer (lo usa la vista) =====
    //cambio un tile
    void suscribir_tile_cambiado(AvisoTile aviso);
    //se creo, cargo o cambio de tamaño el mapa: hay que redibujar todo
    void suscribir_mapa_reemplazado(AvisoSimple aviso);
    //se puso o saco algun portal, cama, enemigo, etc.
    void suscribir_elementos_cambiados(AvisoSimple aviso);

    // ===== Archivo =====
    //lanzan excepcion si algo falla

    //mapa vacio con ese nombre. No escribe nada hasta guardar
    void crear(const std::string& nombre, int tipo, int ancho, int alto);
    /*
    ruta_archivo es el .toml a abrir. El nombre del mapa es el que esta dentro del archivo,
    y tiene que coincidir con el nombre del archivo.
    Si falla, el modelo queda sin mapa (hay_mapa() == false) y avisa que se reemplazo
    */
    void cargar(const std::string& ruta_archivo);
    //escribe carpeta/<nombre>.toml (crea la carpeta si no existe) y devuelve esa ruta
    std::string guardar(const std::string& carpeta);

    // ===== Consultas =====
    bool hay_mapa() const;
    bool tiene_cambios_sin_guardar() const;

    std::string get_nombre() const;
    int get_tipo() const;
    int get_ancho() const;
    int get_alto() const;
    bool esta_en_rango(int x, int y) const;
    
    //parametros invalidos lanza excepcion
    int get_id_tile(Capa capa, int x, int y) const;

    const std::vector<Aparicion>& get_apariciones() const;
    const std::vector<Portal>& get_portales() const;
    const std::vector<Enemigo>& get_enemigos() const;
    const std::vector<Trampa>& get_trampas() const;
    const std::vector<CofreOro>& get_cofres_oro() const;
    const std::vector<Mineral>& get_minerales() const;
    const std::vector<NPC>& get_npcs() const;
    const std::vector<Cama>& get_camas() const;
    const std::vector<SetComunitario>& get_sets_comunitarios() const;

    // ===== Edicion =====
    //parametros invalidos lanza excepcion
    void cambiar_nombre(const std::string& nombre_nuevo); //solo a-zA-Z0-9_-
    void cambiar_tipo(int nuevo_tipo);
    void cambiar_tamanio(int nuevo_ancho, int nuevo_alto);
    void set_id_tile(Capa capa, int x, int y, int tile_id);

    //poner_*: agrega el elemento
    //sacar_*: saca el elemento que ocupa el tile (x, y), si hay
    void poner_aparicion(const Aparicion& aparicion);
    void sacar_aparicion(int x, int y);

    void poner_portal(const Portal& portal);
    void sacar_portal(int x, int y);

    void poner_enemigo(const Enemigo& enemigo);
    void sacar_enemigo(int x, int y);

    void poner_trampa(const Trampa& trampa);
    void sacar_trampa(int x, int y);

    void poner_cofre_oro(const CofreOro& cofre);
    void sacar_cofre_oro(int x, int y);

    void poner_mineral(const Mineral& mineral);
    void sacar_mineral(int x, int y);

    void poner_npc(const NPC& npc);
    void sacar_npc(int x, int y);

    void poner_cama(const Cama& cama);
    void sacar_cama(int x, int y);

    void poner_set_comunitario(const SetComunitario& set);
    void sacar_set_comunitario(int x, int y);
};

#endif
