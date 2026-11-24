#include "iconos_objetos.h"

IconosObjetos::IconosObjetos(SDL2pp::Renderer& renderizador, HojaMinerales& minerales):
    renderizador(renderizador),
    minerales(minerales),
    pico(renderizador, RUTA_PICO),
    espada(renderizador, RUTA_ESPADA),
    pala(renderizador, RUTA_PALA),
    misc(renderizador, RUTA_MISC_TOWN),
    cultivos(renderizador, RUTA_CULTIVOS),
    leche(renderizador, RUTA_LECHE),
    huevo(renderizador, RUTA_HUEVOS),
    deco_barril_armas(renderizador, RUTA_DECO_BARRIL_ARMAS),
    deco_flor_1(renderizador, RUTA_DECO_FLOR_1),
    deco_flor_2(renderizador, RUTA_DECO_FLOR_2),
    deco_cuadro_1(renderizador, RUTA_DECO_CUADRO_1),
    deco_cuadro_2(renderizador, RUTA_DECO_CUADRO_2),
    deco_pino(renderizador, RUTA_DECO_PINO),
    deco_estatua_esqueleto(renderizador, RUTA_DECO_ESTATUA_ESQUELETO),
    deco_cuadro_3(renderizador, RUTA_DECO_CUADRO_3),
    deco_estatua_gato(renderizador, RUTA_DECO_ESTATUA_GATO),
    deco_cuadro_calamar(renderizador, RUTA_DECO_CUADRO_CALAMAR),
    deco_estatua(renderizador, RUTA_DECO_ESTATUA),
    cofre(renderizador, RUTA_ICONO_COFRE) {}

void IconosObjetos::dibujar_semilla(int fila_y, const SDL2pp::Rect& destino) {
    renderizador.Copy(cultivos, SDL2pp::Rect(ICONO_SEMILLA_X, fila_y, ICONO_LADO, ICONO_LADO), destino);
}

void IconosObjetos::dibujar_cosecha(int fila_y, const SDL2pp::Rect& destino) {
    renderizador.Copy(cultivos, SDL2pp::Rect(ICONO_COSECHA_X, fila_y, ICONO_LADO, ICONO_LADO), destino);
}

void IconosObjetos::dibujar(TipoObjeto objeto, const SDL2pp::Rect& destino) {
    switch (objeto) {
        case TipoObjeto::PICO:
            renderizador.Copy(pico, SDL2pp::Rect(0, 0, ICONO_PICO_LADO, ICONO_PICO_LADO), destino);
            break;
        case TipoObjeto::REGADERA:
            renderizador.Copy(
                misc, SDL2pp::Rect(ICONO_REGADERA_X, ICONO_REGADERA_Y, ICONO_LADO, ICONO_LADO), destino);
            break;
        case TipoObjeto::PALA:
            renderizador.Copy(
                pala, SDL2pp::Rect(0, 0, ICONO_HERRAMIENTA_LADO, ICONO_HERRAMIENTA_LADO), destino);
            break;
        case TipoObjeto::ESPADA:
            renderizador.Copy(
                espada, SDL2pp::Rect(0, 0, ICONO_HERRAMIENTA_LADO, ICONO_HERRAMIENTA_LADO), destino);
            break;
        case TipoObjeto::SEMILLA_FRUTILLA:
            dibujar_semilla(ICONO_SEMILLA_Y_FRUTILLA, destino);
            break;
        case TipoObjeto::SEMILLA_CEBOLLA_VERDEO:
            dibujar_semilla(ICONO_SEMILLA_Y_CEBOLLA, destino);
            break;
        case TipoObjeto::SEMILLA_PAPA:
            dibujar_semilla(ICONO_SEMILLA_Y_PAPA, destino);
            break;
        case TipoObjeto::SEMILLA_CALABAZA:
            dibujar_semilla(ICONO_SEMILLA_Y_CALABAZA, destino);
            break;
        case TipoObjeto::FRUTILLA:
            dibujar_cosecha(ICONO_COSECHA_Y_FRUTILLA, destino);
            break;
        case TipoObjeto::CEBOLLA_VERDEO:
            dibujar_cosecha(ICONO_COSECHA_Y_CEBOLLA, destino);
            break;
        case TipoObjeto::PAPA:
            dibujar_cosecha(ICONO_COSECHA_Y_PAPA, destino);
            break;
        case TipoObjeto::CALABAZA:
            dibujar_cosecha(ICONO_COSECHA_Y_CALABAZA, destino);
            break;
        case TipoObjeto::LECHE:
            renderizador.Copy(leche, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::HUEVO:
            renderizador.Copy(huevo, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::CARBON:
        case TipoObjeto::LAPISLAZULI:
        case TipoObjeto::PLATA:
        case TipoObjeto::ORO:
            minerales.dibujar(
                objeto, SDL2pp::Rect(destino.x + MARGEN_ICONO_MINERAL,
                    destino.y + MARGEN_ICONO_MINERAL,
                    destino.w - 2 * MARGEN_ICONO_MINERAL,
                    destino.h - 2 * MARGEN_ICONO_MINERAL));
            break;
        case TipoObjeto::DECO_BARRIL_ARMAS:
            renderizador.Copy(deco_barril_armas, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_FLOR_1:
            renderizador.Copy(deco_flor_1, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_FLOR_2:
            renderizador.Copy(deco_flor_2, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_CUADRO_1:
            renderizador.Copy(deco_cuadro_1, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_CUADRO_2:
            renderizador.Copy(deco_cuadro_2, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_PINO:
            renderizador.Copy(deco_pino, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_ESTATUA_ESQUELETO:
            renderizador.Copy(deco_estatua_esqueleto, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_CUADRO_3:
            renderizador.Copy(deco_cuadro_3, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_ESTATUA_GATO:
            renderizador.Copy(deco_estatua_gato, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_CUADRO_CALAMAR:
            renderizador.Copy(deco_cuadro_calamar, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::DECO_ESTATUA:
            renderizador.Copy(deco_estatua, SDL2pp::NullOpt, destino);
            break;
        case TipoObjeto::COFRE:
            renderizador.Copy(cofre, SDL2pp::NullOpt, destino);
            break;
        default:
            break;
    }
}
