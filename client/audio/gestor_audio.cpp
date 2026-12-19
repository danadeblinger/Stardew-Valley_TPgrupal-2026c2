#include "gestor_audio.h"

#include <algorithm>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "common/common_constantes.h"

GestorAudio::GestorAudio():
        volumen_musica(VOLUMEN_INICIAL_MUSICA), volumen_efectos(VOLUMEN_INICIAL_EFECTOS) {
    abrir_mixer();

    if (!mixer) {
        return;
    }
    cargar_pista(Musica::LOBBY, RUTA_MUSICA_LOBBY);
    cargar_pista(Musica::GRANJA, RUTA_MUSICA_GRANJA);
    cargar_pista(Musica::PUEBLO, RUTA_MUSICA_PUEBLO);
    cargar_pista(Musica::CAVERNA, RUTA_MUSICA_CAVERNA);
    cargar_efecto(EfectoSonido::PASOS, RUTA_SFX_PASOS);
    cargar_efecto(EfectoSonido::ATACAR, RUTA_SFX_ATACAR);
    cargar_efecto(EfectoSonido::PICAR, RUTA_SFX_PICAR);
    cargar_efecto(EfectoSonido::REGAR, RUTA_SFX_REGAR);
    cargar_efecto(EfectoSonido::CAVAR, RUTA_SFX_CAVAR);
    cargar_efecto(EfectoSonido::RECIBIR_GOLPE_CALAVERA, RUTA_SFX_RECIBIR_GOLPE_CALAVERA);
    cargar_efecto(EfectoSonido::RECIBIR_GOLPE_ENEMIGO, RUTA_SFX_RECIBIR_GOLPE_ENEMIGO);
    cargar_efecto(EfectoSonido::MORIR, RUTA_SFX_MORIR);
    cargar_efecto(EfectoSonido::FIN_DIA, RUTA_SFX_FIN_DIA);
    cargar_efecto(EfectoSonido::VICTORIA, RUTA_SFX_VICTORIA);
    cargar_efecto(EfectoSonido::ABRIR_COFRE, RUTA_SFX_ABRIR_COFRE);
    cargar_efecto(EfectoSonido::ABRIR_DIALOGO_TEXTO, RUTA_SFX_ABRIR_DIALOGO_TEXTO);
    cargar_efecto(EfectoSonido::CERRAR_DIALOGO_TEXTO, RUTA_SFX_CERRAR_DIALOGO_TEXTO);
    cargar_efecto(EfectoSonido::CAMBIAR_ITEM_INVENTARIO, RUTA_SFX_CAMBIAR_ITEM_INVENTARIO);
    cargar_efecto(EfectoSonido::COMPLETAR_UN_SET, RUTA_SFX_COMPLETAR_UN_SET);
    cargar_efecto(EfectoSonido::COMPRAR, RUTA_SFX_COMPRAR);
    cargar_efecto(EfectoSonido::VENDER, RUTA_SFX_VENDER);
    cargar_efecto(EfectoSonido::RECIBIR_REGALO, RUTA_SFX_RECIBIR_REGALO);
    cargar_efecto(EfectoSonido::REGALAR, RUTA_SFX_REGALAR);
    cargar_efecto(EfectoSonido::MUERTE_ESQUELETO, RUTA_SFX_MUERTE_ESQUELETO);
    cargar_efecto(EfectoSonido::GALLINA, RUTA_SFX_GALLINA);
    cargar_efecto(EfectoSonido::VACA, RUTA_SFX_VACA);

    musica_de_mapa = {{NOMBRE_MAPA_GRANJA, Musica::GRANJA},
                      {NOMBRE_MAPA_INTERIOR_CABANA, Musica::GRANJA},
                      {NOMBRE_MAPA_PUEBLO, Musica::PUEBLO},
                      {NOMBRE_MAPA_CENTRO_COMUNITARIO, Musica::PUEBLO},
                      {NOMBRE_MAPA_CAVERNA, Musica::CAVERNA}};

    aplicar_volumenes();
}

void GestorAudio::abrir_mixer() {
    try {
        mixer.emplace(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS,
                      AUDIO_TAMANIO_BUFFER);
        mixer->AllocateChannels(AUDIO_CANALES_MEZCLA);
    } catch (const std::exception& error) {
        std::cerr << MSG_AUDIO_NO_DISPONIBLE << error.what() << '\n';
        mixer.reset();
    }
}

void GestorAudio::cargar_efecto(EfectoSonido efecto, const char* ruta) {
    try {
        efectos.try_emplace(efecto, std::string(ruta));
    } catch (const std::exception& error) {
        std::cerr << MSG_AUDIO_NO_CARGO << ruta << ": " << error.what() << '\n';
    }
}

void GestorAudio::cargar_pista(Musica musica, const char* ruta) {
    try {
        pistas.try_emplace(musica, std::string(ruta));
    } catch (const std::exception& error) {
        std::cerr << MSG_AUDIO_NO_CARGO << ruta << ": " << error.what() << '\n';
    }
}

int GestorAudio::a_volumen_mixer(int porcentaje) const {
    return porcentaje * MIX_MAX_VOLUME / VOLUMEN_MAXIMO_PORCENTAJE;
}

void GestorAudio::aplicar_volumenes() {
    mixer->SetMusicVolume(a_volumen_mixer(volumen_musica));
    mixer->SetVolume(CANAL_CUALQUIERA, a_volumen_mixer(volumen_efectos));
}

std::optional<EfectoSonido> GestorAudio::efecto_de_accion(
        AccionAnimada accion, const std::optional<TipoEnemigo>& enemigo) const {
    switch (accion) {
        case AccionAnimada::ATACAR:
            if (enemigo) {
                return EfectoSonido::RECIBIR_GOLPE_ENEMIGO;
            }
            return EfectoSonido::ATACAR;

        case AccionAnimada::DISPARAR:
            return EfectoSonido::RECIBIR_GOLPE_CALAVERA;

        case AccionAnimada::PICAR:
            return EfectoSonido::PICAR;

        case AccionAnimada::REGAR:
            return EfectoSonido::REGAR;

        case AccionAnimada::CAVAR:
            return EfectoSonido::CAVAR;

        case AccionAnimada::RECIBIR_GOLPE:
            return EfectoSonido::RECIBIR_GOLPE_ENEMIGO;

        case AccionAnimada::MORIR:
            if (!enemigo) {
                return EfectoSonido::MORIR;
            }
            if (*enemigo == TipoEnemigo::ESQUELETO) {
                return EfectoSonido::MUERTE_ESQUELETO;
            }
            return std::nullopt;

        case AccionAnimada::REVIVIR:
        case AccionAnimada::ORDENAR:
        case AccionAnimada::PONER_HUEVO:
        return std::nullopt;

        default:
            throw std::invalid_argument("Accion desconocida");
    }
}

void GestorAudio::reproducir(EfectoSonido efecto) {
    if (!mixer) {
        return;
    }

    const auto it = efectos.find(efecto);

    if (it == efectos.end()) {
        return;  // el archivo no se pudo cargar
    }

    try {
        mixer->PlayChannel(CANAL_CUALQUIERA, it->second, SIN_REPETICIONES);
    } catch (const std::exception&) {}
}

// Suena en loop y guardamos el canal para poder frenarlo cuando el jugador da el ok
void GestorAudio::iniciar_fin_dia() {
    if (!mixer || canal_fin_dia != SIN_CANAL) {
        return;
    }

    const auto it = efectos.find(EfectoSonido::FIN_DIA);
    if (it == efectos.end()) {
        return;
    }

    try {
        canal_fin_dia = mixer->PlayChannel(CANAL_CUALQUIERA, it->second, REPETIR_INFINITAMENTE);
    } catch (const std::exception&) {}
}

void GestorAudio::reproducir_accion(AccionAnimada accion,
                                    const std::optional<TipoEnemigo>& enemigo) {
    if (const std::optional<EfectoSonido> efecto = efecto_de_accion(accion, enemigo)) {
        reproducir(*efecto);
    }
}

std::optional<EfectoSonido> GestorAudio::efecto_de_chat(TipoChat tipo) const {
    switch (tipo) {
        case TipoChat::COMPRA:
            return EfectoSonido::COMPRAR;

        case TipoChat::VENTA:
            return EfectoSonido::VENDER;

        case TipoChat::SET_COMPLETADO:
            return EfectoSonido::COMPLETAR_UN_SET;

        case TipoChat::PUBLICO:
        case TipoChat::PRIVADO:
        case TipoChat::NPC:
        case TipoChat::ERROR:
        case TipoChat::SISTEMA:
            return std::nullopt;

        default:
            throw std::invalid_argument("Tipo de chat desconocido");
    }
}

void GestorAudio::tocar_musica_lobby() {
    if (!mixer || sonando == Musica::LOBBY) {
        return;
    }
    const auto pista = pistas.find(Musica::LOBBY);
    if (pista == pistas.end()) {
        return;
    }
    try {
        mixer->PlayMusic(pista->second, REPETIR_INFINITAMENTE);
        sonando = Musica::LOBBY;
    } catch (const std::exception& error) {
        std::cerr << MSG_AUDIO_NO_DISPONIBLE << error.what() << '\n';
    }
}

// Si el mapa no esta suena la musica de la granja
void GestorAudio::tocar_musica_de_mapa(const std::string& nombre_mapa) {
    if (!mixer) {
        return;
    }

    const auto mapa = musica_de_mapa.find(nombre_mapa);
    const Musica musica = (mapa != musica_de_mapa.end()) ? mapa->second : Musica::GRANJA;

    if (sonando == musica) {
        return;  // ya esta sonando, no se reinicia
    }

    const auto pista = pistas.find(musica);

    if (pista == pistas.end()) {
        return;
    }

    try {
        mixer->PlayMusic(pista->second, REPETIR_INFINITAMENTE);
        sonando = musica;
    } catch (const std::exception& error) {
        std::cerr << MSG_AUDIO_NO_DISPONIBLE << error.what() << '\n';
    }
}

void GestorAudio::set_volumen_musica(int porcentaje) {
    volumen_musica = std::clamp(porcentaje, 0, VOLUMEN_MAXIMO_PORCENTAJE);
    if (mixer) {
        mixer->SetMusicVolume(a_volumen_mixer(volumen_musica));
    }
}

void GestorAudio::set_volumen_efectos(int porcentaje) {
    volumen_efectos = std::clamp(porcentaje, 0, VOLUMEN_MAXIMO_PORCENTAJE);
    if (mixer) {
        mixer->SetVolume(CANAL_CUALQUIERA, a_volumen_mixer(volumen_efectos));
    }
}

void GestorAudio::pausar_musica() {
    if (mixer) {
        mixer->PauseMusic();
    }
}

void GestorAudio::reanudar_musica() {
    if (mixer) {
        mixer->ResumeMusic();
    }
}

void GestorAudio::detener_musica() {
    if (mixer) {
        mixer->HaltMusic();
    }
    sonando.reset();
}

void GestorAudio::detener_fin_dia() {
    if (!mixer || canal_fin_dia == SIN_CANAL) {
        return;
    }

    mixer->HaltChannel(canal_fin_dia);
    canal_fin_dia = SIN_CANAL;
}

int GestorAudio::get_volumen_musica() const { return volumen_musica; }

int GestorAudio::get_volumen_efectos() const { return volumen_efectos; }
