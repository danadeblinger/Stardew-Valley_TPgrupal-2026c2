#include "game_loop.h"

#include <algorithm>
#include <thread>

#include "common/common_constantes.h"

GameLoop::GameLoop(Sala& sala, const std::string& ruta_mapa):
    sala(sala), 
    ruta_mapa(ruta_mapa), 
    juego();
    proxima_iteracion(0) {}

void GameLoop::run() {
    try {
        juego.emplace(ruta_mapa);
        bucle();
    } catch (...) {
        sala.cerrar(); 
        throw;
    }
    sala.cerrar();
}

// modularizar el loop y revisar si esta es la mejor manera para el tiempo
void GameLoop::bucle() {
    const Duracion ritmo =
        std::chrono::duration_cast<Duracion>(std::chrono::duration<double>(SEGUNDOS_POR_TICK));
    Reloj::time_point t1 = Reloj::now();
    std::uint64_t iteracion = 0;

    while (should_keep_running()) {
        tick(iteracion);

        Duracion descanso = ritmo - (Reloj::now() - t1);
        if (descanso < Duracion::zero()) {
            const Duracion atraso = -descanso;
            descanso = ritmo - atraso % ritmo;
            const Duracion perdido = atraso + descanso;
            t1 += perdido;
            iteracion += static_cast<std::uint64_t>(perdido / ritmo);
        }
        
        std::this_thread::sleep_for(descanso);
        t1 += ritmo;
        ++iteracion;
    }
}

void GameLoop::tick(std::uint64_t iteracion) {
    procesar_comandos();
    avanzar_juego(iteracion);
    sala.publicar_snapshot(juego->get_snapshot());
    publicar_inventarios();
}

void GameLoop::publicar_inventarios() {
    for (const auto& [id, inventario]: juego.sacar_inventarios_modificados()) {
        if (!sala.publicar_inventario(id, inventario)) {
            juego.marcar_inventario_modificado(id);  // cola llena: reintenta en el proximo tick
        }
    }
}

void GameLoop::procesar_comandos() {
    std::optional<ComandoPtr> comando = sala.sacar_comando();
    while (comando) {
        (*comando)->ejecutar(juego);
        comando = sala.sacar_comando();
    }
}

void GameLoop::avanzar_juego(std::uint64_t iteracion) {
    const std::uint64_t pendientes =
            std::min(iteracion - proxima_iteracion + 1, MAX_ACTUALIZACIONES_POR_TICK);
    for (std::uint64_t i = 0; i < pendientes; ++i) {
        juego.actualizar(SEGUNDOS_POR_TICK);
    }
    proxima_iteracion = iteracion + 1;
}

