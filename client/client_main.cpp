
#include <iostream>
#include <exception>

#include <SDL2pp/SDL2pp.hh>
#include "client_evento.h"

int main() try {
    SDL2pp::SDL sdl(SDL_INIT_VIDEO);

    SDL2pp::Window ventana(
        "Prueba de teclado",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        640, 480,
        SDL_WINDOW_RESIZABLE
    );

   SDL2pp::Renderer renderizador(
    ventana, -1, SDL_RENDERER_SOFTWARE
    );

    std::cout << "Prueba de teclado iniciada.\n";
    std::cout << "Usa W, A, S y D para moverte.\n";
    std::cout << "Presiona Escape para salir.\n" << std::flush;

    bool en_ejecucion = true;

    while (en_ejecucion) {
        SDL_Event evento;

        while (SDL_PollEvent(&evento)) {
            Movimiento movimiento = procesar_evento(evento);

            switch (movimiento) {
            case Movimiento::ARRIBA:
                std::cout << "Movimiento: arriba\n";
                break;

            case Movimiento::ABAJO:
                std::cout << "Movimiento: abajo\n";
                break;

            case Movimiento::IZQUIERDA:
                std::cout << "Movimiento: izquierda\n";
                break;

            case Movimiento::DERECHA:
                std::cout << "Movimiento: derecha\n";
                break;

            case Movimiento::SALIR:
                en_ejecucion = false;
                break;

            case Movimiento::NINGUNO:
                break;
            }
        }

        renderizador.Clear();
        renderizador.Present();
        SDL_Delay(1);
    }

    return 0;
} catch (const std::exception&) {
    std::cerr << "Error" << '\n';
    return 1;
}
