#include "monitor_lobby.h"


MonitorLobby::MonitorLobby(const CatalogoMundos& catalogo_mundos,
                           const RegistroObjetos& registro_objetos,
                           const ConfiguracionJuego& configuracion):
        catalogo_mundos(catalogo_mundos),
        registro_objetos(registro_objetos),
        configuracion(configuracion),
        persistencia(RUTA_DIRECTORIO_PARTIDAS_PERSISTENCIA) {}

MonitorLobby::~MonitorLobby() {
    for (auto& entrada: partidas) {
        entrada.second.detener();
    }
}

std::optional<ResultadoUnion> MonitorLobby::unir_a(Sala& sala, const std::string& nombre_personaje,
                                                   EstiloPelo estilo_pelo,
                                                   const ColaActualizacionPtr& cola,
                                                   const ColorRopa& ropa) {
    const std::optional<std::uint32_t> id =
            sala.agregar_jugador(nombre_personaje, cola, estilo_pelo, ropa);
    if (!id) {
        return std::nullopt;
    }
    return ResultadoUnion{sala, *id};
}

uint32_t MonitorLobby::reservar_id_partida() {
    std::uint32_t id = persistencia.obtener_nuevo_id_partida();
    while (partidas.count(id) > 0 || persistencia.existe_partida(id)) {
        id = persistencia.obtener_nuevo_id_partida();
    }
    return id;
}

void MonitorLobby::limpiar_partidas_vacias() {
    for (auto it = partidas.begin(); it != partidas.end();) {
        if (it->second.obtener_info().jugadores_actuales == 0) {
            const std::uint32_t id_vacia = it->first;
            const auto it_cod = partida_a_codigo.find(id_vacia);
            if (it_cod != partida_a_codigo.end()) {
                codigo_a_partida.erase(it_cod->second);
                partida_a_codigo.erase(it_cod);
            }
            it->second.detener();
            it = partidas.erase(it);
        } else {
            ++it;
        }
    }
}

std::optional<ResultadoUnion> MonitorLobby::crear_partida(
        const std::string& nombre, const std::string& nombre_personaje, EstiloPelo estilo_pelo,
        std::uint8_t max_jugadores, const std::string& nombre_mundo,
        const ColaActualizacionPtr& cola, const ColorRopa& ropa) {
    if (max_jugadores == 0 || max_jugadores > configuracion.get_max_jugadores()) {
        return std::nullopt;
    }
    if (!catalogo_mundos.existe(nombre_mundo)) {
        return std::nullopt;
    }

    // El lock se mantiene hasta el final asi ningun otro hilo puede ver la
    // partida vacia y borrarla (limpiar_partidas_vacias) antes de agregar al jugador.
    std::lock_guard<std::mutex> lock(mtx);
    limpiar_partidas_vacias();
    // Vemos si el jugador ya tiene una partida con este nombre
    if (persistencia.existe_partida_de(nombre_personaje, nombre)) {
        return std::nullopt;
    }

    // Si la partida recien se creó y aun no se guardó, revisamos las partidas activas en memoria
    // para evitar que el mismo dueño cree dos partidas con el mismo nombre
    for (const auto& [id_activa, partida_activa]: partidas) {
        const InfoPartida info = partida_activa.obtener_info();
        if (info.duenio == nombre_personaje && info.nombre == nombre) {
            return std::nullopt;
        }
    }

    const std::uint32_t nuevo_id = reservar_id_partida();
    const auto resultado =
            partidas.try_emplace(nuevo_id, nuevo_id, nombre, nombre_personaje, max_jugadores,
                                 catalogo_mundos.get(nombre_mundo), registro_objetos, configuracion,
                                 std::nullopt, persistencia);
    if (!resultado.second) {
        return std::nullopt;
    }

    Partida& partida = resultado.first->second;
    const std::optional<ResultadoUnion> unido =
            unir_a(partida.obtener_sala(), nombre_personaje, estilo_pelo, cola, ropa);
    partida.iniciar();
    return unido;
}
std::optional<ResultadoUnion> MonitorLobby::unirse(uint32_t id_partida,
                                                   const std::string& nombre_personaje,
                                                   EstiloPelo estilo_pelo,
                                                   const ColaActualizacionPtr& cola,
                                                   const ColorRopa& ropa) {
    std::lock_guard<std::mutex> lock(mtx);
    limpiar_partidas_vacias();
    const auto it = partidas.find(id_partida);
    if (it == partidas.end()) {
        return std::nullopt;
    }
    return unir_a(it->second.obtener_sala(), nombre_personaje, estilo_pelo, cola, ropa);
}

std::optional<ResultadoUnion> MonitorLobby::unirse_por_codigo(uint32_t codigo,
                                                              const std::string& nombre_personaje,
                                                              EstiloPelo estilo_pelo,
                                                              const ColaActualizacionPtr& cola,
                                                              const ColorRopa& ropa) {
    std::unique_lock<std::mutex> lock(mtx);
    limpiar_partidas_vacias();
    const auto it = codigo_a_partida.find(codigo);
    if (it != codigo_a_partida.end()) {
        const std::uint32_t id_partida = it->second;
        lock.unlock();
        return unirse(id_partida, nombre_personaje, estilo_pelo, cola, ropa);
    }

    const std::optional<std::uint32_t> id_partida = persistencia.buscar_partida_por_codigo(codigo);
    if (!id_partida.has_value()) {
        return std::nullopt;
    }

    lock.unlock();
    return retomar_partida(*id_partida, nombre_personaje, cola);
}

std::vector<std::string> MonitorLobby::listar_mundos() const { return catalogo_mundos.nombres(); }

std::vector<InfoPartida> MonitorLobby::listar(const std::string& nombre_personaje) const {
    std::lock_guard<std::mutex> lock(mtx);
    // Combinamos lo guardado en memoria con lo guardado en disco
    std::vector<InfoPartida> lista = persistencia.listar_partidas_de(nombre_personaje);
    for (InfoPartida& info: lista) {
        const auto it = partidas.find(info.id);
        if (it != partidas.end()) {
            info = it->second.obtener_info();
        }
    }
    // Aspecto con el que ese personaje juega cada partida (lo guardado en disco)
    for (InfoPartida& info: lista) {
        const std::optional<DataPartida> guardada = persistencia.cargar_partida(info.id);
        const DataJugador* jugador =
                guardada ? guardada->buscar_jugador(nombre_personaje) : nullptr;
        if (jugador != nullptr) {
            info.estilo_pelo = jugador->estilo_pelo;
            info.ropa = jugador->ropa;
        }
    }
    return lista;
}

std::optional<ResultadoUnion> MonitorLobby::retomar_partida(uint32_t id_partida,
                                                            const std::string& nombre_personaje,
                                                            const ColaActualizacionPtr& cola) {
    // el lock se mantiene hasta haber agregado al jugador.
    std::lock_guard<std::mutex> lock(mtx);
    limpiar_partidas_vacias();

    // Si ya esta levantada en memoria, nos unimos directo a la sala
    const auto it = partidas.find(id_partida);
    if (it != partidas.end()) {
        return unir_a(it->second.obtener_sala(), nombre_personaje, EstiloPelo::LONG, cola);
    }

    // Si no esta en memoria, la cargamos
    std::optional<DataPartida> partida_guardada = persistencia.cargar_partida(id_partida);
    if (!partida_guardada.has_value()) {
        return std::nullopt;
    }

    // Las partidas guardadas antes de poder elegir mundo no lo tienen anotado
    const std::string nombre_mundo =
            partida_guardada->mundo.empty() ? NOMBRE_MUNDO_POR_DEFECTO : partida_guardada->mundo;
    if (!catalogo_mundos.existe(nombre_mundo)) {
        return std::nullopt;  // el mundo de la partida ya no esta (o dejo de ser valido)
    }

    const std::string nombre_partida = partida_guardada->nombre;
    const std::string duenio = partida_guardada->duenio;
    const std::uint8_t cant_max_jugadores = partida_guardada->max_jugadores;
    const std::optional<std::uint32_t> codigo_guardado = partida_guardada->codigo;
    if (codigo_guardado.has_value() && *codigo_guardado != 0) {
        partida_a_codigo[id_partida] = *codigo_guardado;
        codigo_a_partida[*codigo_guardado] = id_partida;
    }

    const auto resultado =
            partidas.try_emplace(id_partida, id_partida, nombre_partida, duenio, cant_max_jugadores,
                                 catalogo_mundos.get(nombre_mundo), registro_objetos, configuracion,
                                 std::move(partida_guardada), persistencia);
    if (!resultado.second) {
        return std::nullopt;
    }

    Partida& partida = resultado.first->second;
    if (codigo_guardado.has_value() && *codigo_guardado != 0) {
        partida.obtener_sala().establecer_codigo(*codigo_guardado);
    }

    const std::optional<ResultadoUnion> unido =
            unir_a(partida.obtener_sala(), nombre_personaje, EstiloPelo::LONG, cola);
    partida.iniciar();
    return unido;
}


std::optional<uint32_t> MonitorLobby::obtener_codigo(uint32_t id_partida) {
    std::unique_lock<std::mutex> lock(mtx);

    // No se encontró la partida
    const auto it_partida = partidas.find(id_partida);
    if (it_partida == partidas.end()) {
        return std::nullopt;
    }

    const auto it = partida_a_codigo.find(id_partida);
    if (it != partida_a_codigo.end()) {
        return it->second;
    }
    const ConfigCodigos& codigos = configuracion.get_codigos_info();
    uint32_t codigo =
            static_cast<uint32_t>(rng.obtener_entre(codigos.codigo_min, codigos.codigo_max));

    // Buscamos hasta encontrar uno diferente
    while (codigo_a_partida.find(codigo) != codigo_a_partida.end()) {
        codigo = static_cast<uint32_t>(rng.obtener_entre(codigos.codigo_min, codigos.codigo_max));
    }

    partida_a_codigo.emplace(id_partida, codigo);
    codigo_a_partida.emplace(codigo, id_partida);
    it_partida->second.obtener_sala().establecer_codigo(codigo);
    lock.unlock();
    return codigo;
}
