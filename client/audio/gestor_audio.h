#ifndef GESTOR_AUDIO_H
#define GESTOR_AUDIO_H

#include <cstdint>
#include <map>
#include <optional>
#include <string>

#include <SDL2pp/Chunk.hh>
#include <SDL2pp/Mixer.hh>
#include <SDL2pp/Music.hh>

#include "common/common_dtos.h"

enum class EfectoSonido : std::uint8_t {
    PASOS, ATACAR, DISPARAR, PICAR, REGAR, CAVAR, REVIVIR, RECIBIR_GOLPE, MORIR, FIN_DIA, VICTORIA
};

enum class Musica : std::uint8_t { GRANJA, PUEBLO, CAVERNA };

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
    
    void abrir_mixer();
    void cargar_efecto(EfectoSonido efecto, const char* ruta);
    void cargar_pista(Musica musica, const char* ruta);
    void aplicar_volumenes();
    int a_volumen_mixer(int porcentaje) const;
    
    EfectoSonido efecto_de_accion(AccionAnimada accion) const;

public:
    GestorAudio();
    
    GestorAudio(const GestorAudio&) = delete;
    GestorAudio& operator=(const GestorAudio&) = delete;

    void reproducir(EfectoSonido efecto);
    void reproducir_accion(AccionAnimada accion);
    void tocar_musica_de_mapa(const std::string& nombre_mapa);
    void set_volumen_musica(int porcentaje);
    void set_volumen_efectos(int porcentaje);
    
    int get_volumen_musica() const;
    int get_volumen_efectos() const;
};

#endif
