#include <thread>

#include "cliente.h"

Cliente::Cliente(const char* hostname, const char* puerto):
    sdl(SDL_INIT_VIDEO),
    protocolo(Socket(hostname, puerto)),
    running(true)
{}

void Cliente::ejecutar() {

    SDL2pp::Window ventana(
        "Stardew Valley",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        640, 480,
        SDL_WINDOW_RESIZABLE);

    SDL2pp::Renderer renderizador(
        ventana, -1, SDL_RENDERER_SOFTWARE);

    const Duracion delta =
        std::chrono::duration_cast<Duracion>(std::chrono::duration<double>(SEGUNDOS_POR_FRAME));
    Reloj::time_point t_inicio, t_final;

    while (this->running) {
        t_inicio = Reloj::now();

        




        t_final = Reloj::now();
        Duracion t_transcurrido = t_final - t_inicio;
        if (t_transcurrido < delta) {
            std::chrono::steady_clock::duration t_restante = delta - t_transcurrido;
            std::this_thread::sleep_for(t_restante);
        }
    }
}

void Cliente::enviar_accion(const Accion& accion) {
    protocolo.enviar_accion(accion);
}

JuegoSnapshot Cliente::recibir_snapshot() {
    return protocolo.recibir_snapshot();
}
