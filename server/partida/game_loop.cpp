#include "game_loop.h"

#include <algorithm>
#include <thread>
#include <vector>

#include "common/common_constantes.h"

GameLoop::GameLoop(Sala& sala, const GestorMapas& gestor_mapa,
                   const RegistroObjetos& registro_objetos, const ConfiguracionJuego& configuracion,
                   std::optional<DataPartida> data, const GestorPersistencia& persistencia):
        sala(sala),
        juego(gestor_mapa, registro_objetos, configuracion, data),
        persistencia(persistencia),
        proxima_iteracion(0) {}

void GameLoop::run() {
    try {
        bucle();
    } catch (...) {
        sala.cerrar();
        throw;
    }
    sala.cerrar();
}

// El juego intenta ejecutar sus actualizaciones a un ritmo constante
void GameLoop::bucle() {
    const Duracion ritmo =
            std::chrono::duration_cast<Duracion>(std::chrono::duration<double>(SEGUNDOS_POR_TICK));

    // toma un marca de tiempo antes de arrancar
    RelojSistema::time_point t1 = RelojSistema::now();
    std::uint64_t iteracion = 0;

    while (should_keep_running()) {
        tick(iteracion);

        // mide el tiempo transcurrido
        Duracion descanso = ritmo - (RelojSistema::now() - t1);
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
    publicar_snapshot();
}

// obtiene loscomandos que enviaron losjugadores
void GameLoop::procesar_comandos() {
    std::optional<ComandoPtr> comando = sala.sacar_comando();
    while (comando) {
        despachar((*comando)->ejecutar(juego));
        comando = sala.sacar_comando();
    }
}


void GameLoop::avanzar_juego(std::uint64_t iteracion) {
    const std::uint64_t actualizaciones_pendientes =
            std::min(iteracion - proxima_iteracion + 1, MAX_ACTUALIZACIONES_POR_TICK);
    for (std::uint64_t i = 0; i < actualizaciones_pendientes; ++i) {
        despachar(juego.actualizar(SEGUNDOS_POR_TICK));
    }
    proxima_iteracion = iteracion + 1;
}

// envía el estado actualizado del juego a los jugadores
void GameLoop::publicar_snapshot() {
    for (const std::string& nombre: juego.nombres_mapas()) {
        const std::vector<std::uint32_t> ids = juego.ids_en_mapa(nombre);
        if (ids.empty()) {
            continue;  // asi no armamos snapshot de un mapa vacio
        }
        const MensajeServidor snapshot = juego.get_snapshot(nombre);
        for (const std::uint32_t id: ids) {
            sala.enviar_descartable_a(id, snapshot);
        }
    }
}

// procesa los resultados de las acciones del juego
void GameLoop::despachar(const ResultadoAccionCliente& resultado) {
    for (const EnvioResultado& envio: resultado.get_envios()) {
        std::visit([&](const auto& destino) { enviar(destino, envio.mensaje); }, envio.destino);
    }
    if (resultado.partida_debe_guardarse()) {
        const InfoPartida info = sala.obtener_info();
        DataPartida datos = juego.obtener_datos();
        datos.id = info.id;
        datos.nombre = info.nombre;
        datos.duenio = info.duenio;
        datos.max_jugadores = info.max_jugadores;
        datos.codigo = sala.obtener_codigo();
        persistencia.guardar_partida(info.id, datos);
    }
}

void GameLoop::enviar(const AJugador& destino, const MensajeServidor& mensaje) {
    sala.enviar_a(destino.id, mensaje);
}

void GameLoop::enviar(const ATodos&, const MensajeServidor& mensaje) {
    sala.enviar_a_todos(mensaje);
}

void GameLoop::enviar(const AMapa& destino, const MensajeServidor& mensaje) {
    for (const std::uint32_t id: juego.ids_en_mapa(destino.nombre)) {
        sala.enviar_a(id, mensaje);
    }
}
