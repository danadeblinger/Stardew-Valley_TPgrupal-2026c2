#include <iostream>
#include <exception>

#include <SDL2pp/SDL2pp.hh>
#include "cliente_evento.h"
#include "cliente.h"
#include "common/common_comandos.h"

int main() try {
    SDL2pp::SDL sdl(SDL_INIT_VIDEO);
    Cliente cliente("localhost", "8080");

    SDL2pp::Window ventana(
        "Prueba de movimiento",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        640, 480,
        SDL_WINDOW_RESIZABLE
    );

    SDL2pp::Renderer renderizador(
        ventana, -1, SDL_RENDERER_SOFTWARE
    );

    std::cout << "Prueba de movimiento iniciada.\n";
    std::cout << "Mantené W, A, S o D para moverte.\n";
    std::cout << "Soltá la tecla para detenerte.\n";
    std::cout << "Presioná Escape para salir.\n" << std::flush;

    bool en_ejecucion = true;

    while (en_ejecucion) {
        SDL_Event evento;

        while (SDL_PollEvent(&evento)) {
            EventoMovimiento resultado = procesar_evento(evento);

            if (resultado.movimiento == Movimiento::SALIR) {
                en_ejecucion = false;
                break;
            }

            if (resultado.movimiento == Movimiento::NINGUNO) {
                continue;
            }

            Accion accion;
            if (resultado.tecla_presionada) {
                accion.tipo = COMENZAR_MOVIMIENTO;
            } else {
                accion.tipo = DETENER_MOVIMIENTO;
            }

            switch (resultado.movimiento) {
            case Movimiento::ARRIBA:
                std::cout << "tecla w presionada" << '\n';
                accion.direccion = Direccion::ARRIBA;
                break;

            case Movimiento::ABAJO:
                std::cout << "tecla s presionada" << '\n';
                accion.direccion = Direccion::ABAJO;
                break;

            case Movimiento::IZQUIERDA:
                std::cout << "tecla a presionada" << '\n';
                accion.direccion = Direccion::IZQUIERDA;
                break;

            case Movimiento::DERECHA:
                std::cout << "tecla d presionada" << '\n';
                accion.direccion = Direccion::DERECHA;
                break;
            
            default:
                continue;
            }
            cliente.enviar_accion(accion);
        }

        renderizador.Clear();
        renderizador.Present();

        SDL_Delay(1);
    }

    return 0;
} catch (const std::exception& e) {
    std::cerr << "Error" << e.what() << '\n';
    return 1;
}
