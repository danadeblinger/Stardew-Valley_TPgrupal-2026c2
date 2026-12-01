#include "herramientas.h"

#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

bool Espada::usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
                  ResultadoAccionCliente& resultado) const {
    return mundo.atacar_en(zona, jugador, resultado);
}

AccionAnimada Espada::accion() const { return AccionAnimada::ATACAR; }

bool Regadera::usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
                    ResultadoAccionCliente& resultado) const {
    return mundo.trabajar_en(zona, TipoObjeto::REGADERA, jugador, resultado);
}

AccionAnimada Regadera::accion() const { return AccionAnimada::REGAR; }

bool Pico::usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
                ResultadoAccionCliente& resultado) const {
    return mundo.trabajar_en(zona, TipoObjeto::PICO, jugador, resultado);
}

AccionAnimada Pico::accion() const { return AccionAnimada::PICAR; }

bool Pala::usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
                ResultadoAccionCliente& resultado) const {
    return mundo.cavar_en(zona, jugador, resultado);
}

AccionAnimada Pala::accion() const { return AccionAnimada::CAVAR; }
