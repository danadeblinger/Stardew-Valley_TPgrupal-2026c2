#include "sala.h"

#include <memory>
#include <stdexcept>
#include <vector>

#include "common/common_constantes.h"
#include "server/partida/comandos/comandos_juego.h"

Sala::Sala(std::uint32_t id, const std::string& nombre, const std::string& duenio,std::uint8_t max_jugadores):
        id(id),
        duenio(duenio),
        nombre(nombre),
        max_jugadores(max_jugadores),
        proximo_id(1),
        cola_comandos(MAX_ACCIONES_PENDIENTES) {}


std::optional<std::uint32_t> Sala::agregar_jugador(const std::string& nombre_personaje,
                                                   const ColaActualizacionPtr& cola) {
    std::uint32_t id_jugador = 0;
    {
        std::lock_guard<std::mutex> lock(mtx);
        if (colas_jugadores.size() >= max_jugadores) {
            return std::nullopt;
        }
        id_jugador = proximo_id++;
        colas_jugadores.emplace(id_jugador, cola);
    }
    // lo dejo fuera del lock porque push puede bloquear si la cola esta llena
    cola_comandos.push(std::make_shared<ComandoCrearJugador>(id_jugador, nombre_personaje));
    return id_jugador;
}
void Sala::quitar_jugador(std::uint32_t id) {
    {
        std::lock_guard<std::mutex> lock(mtx);
        const auto it = colas_jugadores.find(id);
        if (it != colas_jugadores.end()) {
            it->second->close();  // despierta al Emisor
            colas_jugadores.erase(it);
        }
    }
    try {
        cola_comandos.push(std::make_shared<ComandoRemoverJugador>(id));
    } catch (const ClosedQueue&) {
        // la partida termino
    }
}

ComandoPtr Sala::crear_comando(const AccionDeJugador& accion) const {
    const std::uint32_t id_jugador = accion.id_jugador;

    if (std::holds_alternative<IniciarMovimientoMensaje>(accion.accion)) {
        const auto& inicio = std::get<IniciarMovimientoMensaje>(accion.accion);
        return std::make_shared<ComandoIniciarMovimiento>(id_jugador, inicio.direccion);
    }
    if (std::holds_alternative<DetenerMovimientoMensaje>(accion.accion)) {
        return std::make_shared<ComandoDetenerMovimiento>(id_jugador);
    }
    if (std::holds_alternative<ChatPublicoMensaje>(accion.accion)) {
        const auto& chat = std::get<ChatPublicoMensaje>(accion.accion);
        return std::make_shared<ComandoChatPublico>(id_jugador, chat.texto);
    }
    if (std::holds_alternative<ChatPrivadoMensaje>(accion.accion)) {
        const auto& chat = std::get<ChatPrivadoMensaje>(accion.accion);
        return std::make_shared<ComandoChatPrivado>(id_jugador, chat.destinatario, chat.texto);
    }
    if (std::holds_alternative<OfrecerRegaloMensaje>(accion.accion)) {
        const auto& regalo = std::get<OfrecerRegaloMensaje>(accion.accion);
        return std::make_shared<ComandoOfrecerRegalo>(id_jugador, regalo.id_objetivo, regalo.casillero,
                                                      regalo.cantidad);
    }
    if (std::holds_alternative<ResponderRegaloMensaje>(accion.accion)) {
        const auto& respuesta = std::get<ResponderRegaloMensaje>(accion.accion);
        return std::make_shared<ComandoResponderRegalo>(id_jugador, respuesta.id_objetivo,
                                                        respuesta.es_aceptado);
    }
    if (std::holds_alternative<InteractuarMensaje>(accion.accion)) {
        const auto& interactuar = std::get<InteractuarMensaje>(accion.accion);
        return std::make_shared<ComandoInteractuar>(id_jugador, interactuar.x_tile, interactuar.y_tile);
    }
    if (std::holds_alternative<DepositarEnCofreMensaje>(accion.accion)) {
        const auto& deposito = std::get<DepositarEnCofreMensaje>(accion.accion);
        return std::make_shared<ComandoDepositarEnCofre>(id_jugador, deposito.id_cofre, deposito.casillero,
                                                         deposito.cantidad);
    }
    if (std::holds_alternative<RetirarDeCofreMensaje>(accion.accion)) {
        const auto& retiro = std::get<RetirarDeCofreMensaje>(accion.accion);
        return std::make_shared<ComandoRetirarDeCofre>(id_jugador, retiro.id_cofre, retiro.casillero,
                                                       retiro.cantidad);
    }

    if (std::holds_alternative<UsarObjetoMensaje>(accion.accion)) {
        const auto& usar = std::get<UsarObjetoMensaje>(accion.accion);
        return std::make_shared<ComandoUsarObjeto>(id_jugador, usar.casillero, usar.x_tile, usar.y_tile);
    }

    if (std::holds_alternative<IniciarDefensaMensaje>(accion.accion)) {
        const auto& defensa = std::get<IniciarDefensaMensaje>(accion.accion);
        return std::make_shared<ComandoIniciarDefensa>(id_jugador, defensa.casillero);
    }

    if (std::holds_alternative<DetenerDefensaMensaje>(accion.accion)) {
        return std::make_shared<ComandoDetenerDefensa>(id_jugador);
    }

    if (std::holds_alternative<ConfirmarFinDiaMensaje>(accion.accion)) {
        return std::make_shared<ComandoConfirmarFinDia>(id_jugador);
    }

    if (std::holds_alternative<ConsultarCatalogoMensaje>(accion.accion)) {
        return std::make_shared<ComandoConsultarCatalogo>(id_jugador);
    }

    if (std::holds_alternative<ComprarMensaje>(accion.accion)) {
        const auto& compra = std::get<ComprarMensaje>(accion.accion);
        return std::make_shared<ComandoComprar>(id_jugador, compra.item, compra.cantidad);
    }
    
    if (std::holds_alternative<VenderMensaje>(accion.accion)) {
        const auto& venta = std::get<VenderMensaje>(accion.accion);
        return std::make_shared<ComandoVender>(id_jugador, venta.item, venta.cantidad);
    }

    if (std::holds_alternative<CheatMensaje>(accion.accion)) {
        const auto& cheat = std::get<CheatMensaje>(accion.accion);
        return std::make_shared<ComandoCheat>(id_jugador, cheat);
    }

    if (std::holds_alternative<AgregarASetMensaje>(accion.accion)) {
        const auto& agregado = std::get<AgregarASetMensaje>(accion.accion);
        return std::make_shared<ComandoAgregarASet>(id_jugador, agregado.item, agregado.cantidad);
    }
    
    if (std::holds_alternative<ConsultarSetMensaje>(accion.accion)) {
        return std::make_shared<ComandoConsultarSet>(id_jugador);
    }

    if (std::holds_alternative<DormirMensaje>(accion.accion)) {
        return std::make_shared<ComandoDormir>(id_jugador);
    }

    throw std::invalid_argument("Accion desconocida");
}

void Sala::encolar_accion(const AccionDeJugador& accion) {
    cola_comandos.push(crear_comando(accion));
}

std::optional<ComandoPtr> Sala::sacar_comando() {
    ComandoPtr comando;
    if (!cola_comandos.try_pop(comando)) {
        return std::nullopt;
    }
    return comando;
}

void Sala::enviar_a(std::uint32_t id, const MensajeServidor& mensaje) {
    std::lock_guard<std::mutex> lock(mtx);
    enviar_confiable(id, mensaje);
}


void Sala::enviar_a_todos(const MensajeServidor& mensaje) {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<std::uint32_t> ids;  // copia de las claves ids
    for (const auto& entrada: colas_jugadores) {
        ids.push_back(entrada.first);
    }
    for (const std::uint32_t id_jugador: ids) {
        enviar_confiable(id_jugador, mensaje);
    }

}

// Mensaje que no se puede perder
void Sala::enviar_confiable(std::uint32_t id, const MensajeServidor& mensaje) {
    const auto it = colas_jugadores.find(id);
    if (it == colas_jugadores.end()) {
        return;  // el jugador se fue
    }
    if (!it->second->try_push(mensaje)) {
        it->second->close();
        colas_jugadores.erase(it);
    }
}

// si no entra, se descarta a proposito
void Sala::enviar_descartable_a(std::uint32_t id, const MensajeServidor& mensaje) {
    std::lock_guard<std::mutex> lock(mtx);
    const auto it = colas_jugadores.find(id);
    if (it != colas_jugadores.end()) {
        it->second->try_push(mensaje);
    }
}

void Sala::cerrar() { cola_comandos.close(); }

void Sala::establecer_codigo(std::uint32_t nuevo_codigo) {
    std::lock_guard<std::mutex> lock(mtx);
    codigo = nuevo_codigo;
}

std::optional<std::uint32_t> Sala::obtener_codigo() const {
    std::lock_guard<std::mutex> lock(mtx);
    return codigo;
}


InfoPartida Sala::obtener_info() const {
    std::lock_guard<std::mutex> lock(mtx);
    bool es_multiplayer = (codigo.has_value());
    return InfoPartida{id, nombre, duenio, static_cast<std::uint8_t>(colas_jugadores.size()),  max_jugadores, es_multiplayer};
}