#ifndef GESTOR_AUDIO_H
#define GESTOR_AUDIO_H

#include <cstdint>
#include <map>
#include <optional>
#include <string>

#include <SDL2pp/Chunk.hh>  // efectos de sonidos cortos
#include <SDL2pp/Mixer.hh>  // motor mezclado de audio
#include <SDL2pp/Music.hh>  // pistas de musicas largas

#include "common/common_dtos.h"
#include "common/common_mensajes.h"

enum class EfectoSonido : std::uint8_t {
    PASOS,
    ATACAR,
    PICAR,
    REGAR,
    CAVAR,
    RECIBIR_GOLPE_CALAVERA,
    RECIBIR_GOLPE_ENEMIGO,
    MORIR,
    FIN_DIA,
    VICTORIA,
    ABRIR_COFRE,
    ABRIR_DIALOGO_TEXTO,
    CERRAR_DIALOGO_TEXTO,
    CAMBIAR_ITEM_INVENTARIO,
    COMPLETAR_UN_SET,
    COMPRAR,
    VENDER,
    RECIBIR_REGALO,
    REGALAR,
    MUERTE_ESQUELETO,
    GALLINA,
    VACA
};

enum class Musica : std::uint8_t { LOBBY, GRANJA, PUEBLO, CAVERNA };

// Musica de fondo y efectos de sonido
class GestorAudio {
private:
    std::optional<SDL2pp::Mixer> mixer;
    std::map<EfectoSonido, SDL2pp::Chunk> efectos;
    std::map<Musica, SDL2pp::Music> pistas;
    std::map<std::string, Musica> musica_de_mapa;
    std::optional<Musica> sonando;

    int volumen_musica;
    int volumen_efectos;
    int canal_fin_dia = SIN_CANAL;

    void abrir_mixer();
    void cargar_efecto(EfectoSonido efecto, const char* ruta);
    void cargar_pista(Musica musica, const char* ruta);
    void aplicar_volumenes();
    int a_volumen_mixer(int porcentaje) const;

    std::optional<EfectoSonido> efecto_de_accion(AccionAnimada accion,
                                                 const std::optional<TipoEnemigo>& enemigo) const;

public:
    GestorAudio();

    GestorAudio(const GestorAudio&) = delete;
    GestorAudio& operator=(const GestorAudio&) = delete;

    void reproducir(EfectoSonido efecto);
    void reproducir_accion(AccionAnimada accion, const std::optional<TipoEnemigo>& enemigo);
    void tocar_musica_de_mapa(const std::string& nombre_mapa);
    void set_volumen_musica(int porcentaje);
    void set_volumen_efectos(int porcentaje);

    void pausar_musica();
    void reanudar_musica();
    void detener_musica();

    void iniciar_fin_dia();
    void detener_fin_dia();

    int get_volumen_musica() const;
    int get_volumen_efectos() const;

    void tocar_musica_lobby();

    std::optional<EfectoSonido> efecto_de_chat(TipoChat tipo) const;
};

#endif
