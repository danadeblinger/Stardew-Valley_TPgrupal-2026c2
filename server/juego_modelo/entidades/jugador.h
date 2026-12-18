#ifndef JUGADOR_H
#define JUGADOR_H

#include <optional>
#include <string>
#include <vector>

#include "common/common_dtos.h"
#include "server/juego_modelo/resultado_accion_cliente.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/persistencia/datos_persistencia.h"

#include "barra.h"
#include "inventario.h"
#include "personaje.h"

class Herramienta;
class MundoMapa;
class Jugador: public Personaje {
private:
    std::string nombre;
    std::string mapa_actual;
    Posicion posicion_cama;
    uint32_t oro;
    Inventario inventario;
    Barra energia;
    bool esta_defendiendo;
    float tiempo_acumulado_defensa;
    bool durmiendo;
    std::optional<uint32_t> npc_actual;
    EstiloPelo estilo_pelo;
    ColorRopa ropa;
    void detener_si_inconsciente();

public:
    Jugador(uint32_t id, const std::string& mapa_inicial, Posicion posicion,
            const std::string& nombre, uint32_t oro_inicial, const ConfigJugador& config,
            EstiloPelo estilo_pelo);

    const std::string& get_nombre() const;
    EstiloPelo get_estilo_pelo() const;
    void set_ropa(const ColorRopa& nueva) { ropa = nueva; }
    uint32_t get_oro() const;
    JugadorDTO get_jugador_dto() const;
    InventarioDTO get_inventario_dto() const;

    void gastar_energia(uint16_t costo);
    bool gastar_oro(uint32_t cantidad);
    bool tiene_poca_energia() const;
    bool esta_grave() const;
    bool esta_inconsciente() const;
    const std::string& get_mapa() const;
    void agregar_oro(uint32_t cantidad);
    void quitar_oro(uint32_t cantidad);
    void agregar_vida(uint32_t cantidad);
    void mejorar_vida_y_energia();
    void quitar_vida(uint32_t cantidad);
    void agregar_energia(uint32_t cantidad);
    void quitar_energia(uint32_t cantidad);
    std::optional<Casillero> retirar_objeto(uint8_t casillero, uint8_t cantidad);
    std::vector<Casillero> retirar_objetos(TipoObjeto objeto, uint8_t cantidad,
                                           Calidad calidad_minima = Calidad::BASE);
    bool tiene_lugar_para_objeto(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const;
    uint32_t contar_objeto(TipoObjeto objeto) const;
    bool guardar_objeto(TipoObjeto objeto, Calidad calidad, uint8_t cantidad);
    std::optional<Casillero> get_objeto_usado(uint8_t casillero) const;

    void usar_herramienta(const Herramienta& herramienta, uint16_t tile_x, uint16_t tile_y,
                          MundoMapa& mundo, ResultadoAccionCliente& resultado);

    void cambiar_mapa(const std::string& nuevo_mapa, const Posicion& nueva_posicion);

    Posicion calcular_proxima_posicion(float delta_time) override;
    void recibir_danio(uint16_t cantidad) override;
    uint16_t get_danio() const override;

    void iniciar_defensa();
    void detener_defensa();
    void actualizar_defensa(float tiempo_transcurrido);

    void despertar();

    void dormir();
    bool esta_durmiendo() const;

    void hablar_con(uint32_t id_npc);
    void dejar_de_hablar();
    std::optional<uint32_t> get_npc_actual() const;

    void establecer_posicion_cama(const Posicion& posicion);
    const Posicion& get_posicion_cama() const;
    void cargar_datos(const DataJugador& datos);
    DataJugador obtener_data() const;
};

#endif
