#ifndef ESCENA_MUNDO_H
#define ESCENA_MUNDO_H

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "client/audio/gestor_audio.h"
#include "client/juego/camara.h"
#include "client/sprites/base/hoja_minerales.h"
#include "client/sprites/base/iconos_objetos.h"
#include "client/sprites/entidades/renderizador_animales.h"
#include "client/sprites/entidades/renderizador_enemigos.h"
#include "client/sprites/entidades/renderizador_jugadores.h"
#include "client/sprites/mundo/renderizador_items.h"
#include "client/sprites/mundo/renderizador_mapa.h"
#include "client/sprites/mundo/renderizador_objetos.h"
#include "client/sprites/mundo/renderizador_proyectiles.h"
#include "client/sprites/mundo/renderizador_sangre.h"
#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "common/common_mensajes.h"

struct EntidadADibujar {
    float y;
    bool es_animal;
    uint32_t id;
};


class EscenaMundo {
private:
    SDL2pp::Renderer& renderizador;
    RenderizadorMapa renderizador_mapa;
    RenderizadorJugadores jugadores_visuales;
    RenderizadorEnemigos enemigos;
    RenderizadorAnimales animales;
    RenderizadorItems items;
    RenderizadorObjetos objetos;
    RenderizadorSangre sangre;
    RenderizadorProyectiles llamas;
    Camara camara;

    std::vector<JugadorDTO> jugadores;
    std::vector<AnimalDTO> animales_actuales;
    std::map<std::uint32_t, TipoEnemigo> tipos_enemigos;
    std::vector<EntidadADibujar> entidades_a_dibujar;
    std::string mapa_actual;
    std::uint32_t id_jugador_local;
    float segundos_hasta_paso;

    bool jugador_local_se_mueve() const;
    void actualizar_pasos(GestorAudio& audio);
    void agregar_jugadores_a_dibujar();
    void agregar_animales_a_dibujar();
    bool comparar_entidades(const EntidadADibujar& a, const EntidadADibujar& b);
    void ordenar_y_dibujar_entidades(const SDL2pp::Point& offset);
    void dibujar_jugadores_y_animales(const SDL2pp::Point& offset);

    std::optional<TipoEnemigo> tipo_de_enemigo(std::uint32_t id) const;

public:
    EscenaMundo(SDL2pp::Renderer& renderizador, HojaMinerales& hoja_minerales,
                IconosObjetos& iconos);

    EscenaMundo(const EscenaMundo&) = delete;
    EscenaMundo& operator=(const EscenaMundo&) = delete;

    void set_id_jugador_local(std::uint32_t id);
    std::uint32_t get_id_jugador_local() const;
    const std::vector<JugadorDTO>& get_jugadores() const;
    SDL2pp::Point get_camara() const;

    void establecer_mapa(const MapaDatosDTO& nuevo, GestorAudio& audio);
    void cambiar_mapa(const CambioMapaMensaje& cambio, GestorAudio& audio);
    void sincronizar_snapshot(const JuegoSnapshot& snapshot);
    void actualizar_animales(const std::vector<AnimalDTO>& nuevos);
    void registrar_accion(const AccionRealizadaMensaje& accion, GestorAudio& audio);

    void agregar_objeto(const ObjetoAgregadoMensaje& mensaje);
    void actualizar_objeto(const ObjetoActualizadoMensaje& mensaje, GestorAudio& audio);
    void eliminar_objeto(std::uint32_t id);

    void registrar_nombre_jugador(std::uint32_t id, const std::string& nombre);

    void avanzar(float segundos, GestorAudio& audio);
    void dibujar();
};

#endif
