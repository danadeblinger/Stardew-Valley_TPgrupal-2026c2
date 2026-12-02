#include "iconos_objetos.h"

#include <algorithm>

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


SDL2pp::Texture& IconosObjetos::obtener_textura_decoracion(TipoObjeto objeto) {
    switch (objeto) {
        case TipoObjeto::DECO_BARRIL_ARMAS:
            return deco_barril_armas;

        case TipoObjeto::DECO_FLOR_1:
            return deco_flor_1;

        case TipoObjeto::DECO_FLOR_2:
            return deco_flor_2;

        case TipoObjeto::DECO_CUADRO_1:
            return deco_cuadro_1;

        case TipoObjeto::DECO_CUADRO_2:
            return deco_cuadro_2;

        case TipoObjeto::DECO_PINO:
            return deco_pino;

        case TipoObjeto::DECO_ESTATUA_ESQUELETO:
            return deco_estatua_esqueleto;

        case TipoObjeto::DECO_CUADRO_3:
            return deco_cuadro_3;

        case TipoObjeto::DECO_ESTATUA_GATO:
            return deco_estatua_gato;

        case TipoObjeto::DECO_CUADRO_CALAMAR:
            return deco_cuadro_calamar;

        case TipoObjeto::DECO_ESTATUA:
            return deco_estatua;

        default:
            throw std::invalid_argument("El objeto no es una decoracion");
    }
}

void IconosObjetos::dibujar_decoracion_en_mundo(TipoObjeto objeto, int posicion_x, int posicion_y) {
    SDL2pp::Texture& textura = obtener_textura_decoracion(objeto);
    const int ancho = textura.GetWidth() * ESCALA_MUNDO;
    const int alto = textura.GetHeight() * ESCALA_MUNDO;
    const int x = posicion_x + (LADO_TILE - ancho) / 2;
    const int y = posicion_y + LADO_TILE - alto;
    const SDL2pp::Rect destino(x, y, ancho, alto);
    renderizador.Copy(textura, SDL2pp::NullOpt, destino);
}

void IconosObjetos::dibujar_textura_ajustada(SDL2pp::Texture& textura,
                                             const SDL2pp::Rect& destino) {
    const int ancho_original = textura.GetWidth();
    const int alto_original = textura.GetHeight();
    const int ancho_disponible = destino.w;
    const int alto_disponible = destino.h;
    const float escala_ancho = static_cast<float>(ancho_disponible) / ancho_original;
    const float escala_alto = static_cast<float>(alto_disponible) / alto_original;
    const float escala = std::min(escala_ancho, escala_alto);
    const int nuevo_ancho = static_cast<int>(ancho_original * escala);
    const int nuevo_alto = static_cast<int>(alto_original * escala);

    const int posicion_x = destino.x + (ancho_disponible - nuevo_ancho) / 2;
    const int posicion_y = destino.y + (alto_disponible - nuevo_alto) / 2;

    SDL2pp::Rect destino_ajustado(posicion_x, posicion_y, nuevo_ancho, nuevo_alto);
    renderizador.Copy(textura, SDL2pp::NullOpt, destino_ajustado);
}


void IconosObjetos::dibujar_semilla(int fila_y, const SDL2pp::Rect& destino) {
    renderizador.Copy(cultivos, SDL2pp::Rect(ICONO_SEMILLA_X, fila_y, ICONO_LADO, ICONO_LADO),
                      destino);
}

void IconosObjetos::dibujar_cosecha(TipoObjeto objeto, const SDL2pp::Rect& destino,
                                    Calidad calidad) {
    int fila_y;
    switch (objeto) {
        case TipoObjeto::FRUTILLA:
            fila_y = ICONO_COSECHA_Y_FRUTILLA;
            break;

        case TipoObjeto::CEBOLLA_VERDEO:
            fila_y = ICONO_COSECHA_Y_CEBOLLA;
            break;

        case TipoObjeto::PAPA:
            fila_y = ICONO_COSECHA_Y_PAPA;
            break;

        case TipoObjeto::CALABAZA:
            fila_y = ICONO_COSECHA_Y_CALABAZA;
            break;

        default:
            return;
    }
    const int columna_calidad = static_cast<int>(calidad);
    const int x = ICONO_COSECHA_X + columna_calidad * ICONO_LADO;
    renderizador.Copy(cultivos, SDL2pp::Rect(x, fila_y, ICONO_LADO, ICONO_LADO), destino);
}

void IconosObjetos::dibujar(TipoObjeto objeto, const SDL2pp::Rect& destino) {
    switch (objeto) {
        case TipoObjeto::PICO:
            renderizador.Copy(pico, SDL2pp::Rect(0, 0, ICONO_PICO_LADO, ICONO_PICO_LADO), destino);
            break;
        case TipoObjeto::REGADERA:
            renderizador.Copy(
                    misc, SDL2pp::Rect(ICONO_REGADERA_X, ICONO_REGADERA_Y, ICONO_LADO, ICONO_LADO),
                    destino);
            break;
        case TipoObjeto::PALA:
            renderizador.Copy(pala,
                              SDL2pp::Rect(0, 0, ICONO_HERRAMIENTA_LADO, ICONO_HERRAMIENTA_LADO),
                              destino);
            break;
        case TipoObjeto::ESPADA:
            renderizador.Copy(espada,
                              SDL2pp::Rect(0, 0, ICONO_HERRAMIENTA_LADO, ICONO_HERRAMIENTA_LADO),
                              destino);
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
            minerales.dibujar(objeto, SDL2pp::Rect(destino.x + MARGEN_ICONO_MINERAL,
                                                   destino.y + MARGEN_ICONO_MINERAL,
                                                   destino.w - 2 * MARGEN_ICONO_MINERAL,
                                                   destino.h - 2 * MARGEN_ICONO_MINERAL));
            break;
        case TipoObjeto::DECO_BARRIL_ARMAS:
            dibujar_textura_ajustada(deco_barril_armas, destino);
            break;
        case TipoObjeto::DECO_FLOR_1:
            dibujar_textura_ajustada(deco_flor_1, destino);
            break;
        case TipoObjeto::DECO_FLOR_2:
            dibujar_textura_ajustada(deco_flor_2, destino);
            break;
        case TipoObjeto::DECO_CUADRO_1:
            dibujar_textura_ajustada(deco_cuadro_1, destino);
            break;
        case TipoObjeto::DECO_CUADRO_2:
            dibujar_textura_ajustada(deco_cuadro_2, destino);
            break;
        case TipoObjeto::DECO_PINO:
            dibujar_textura_ajustada(deco_pino, destino);
            break;
        case TipoObjeto::DECO_ESTATUA_ESQUELETO:
            dibujar_textura_ajustada(deco_estatua_esqueleto, destino);
            break;
        case TipoObjeto::DECO_CUADRO_3:
            dibujar_textura_ajustada(deco_cuadro_3, destino);
            break;
        case TipoObjeto::DECO_ESTATUA_GATO:
            dibujar_textura_ajustada(deco_estatua_gato, destino);
            break;
        case TipoObjeto::DECO_CUADRO_CALAMAR:
            dibujar_textura_ajustada(deco_cuadro_calamar, destino);
            break;
        case TipoObjeto::DECO_ESTATUA:
            dibujar_textura_ajustada(deco_estatua, destino);
            break;
        case TipoObjeto::COFRE:
            renderizador.Copy(cofre, SDL2pp::NullOpt, destino);
            break;
        default:
            break;
    }
}
