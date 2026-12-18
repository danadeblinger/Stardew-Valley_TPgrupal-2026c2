#include "sala.h"

#include <algorithm>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <vector>

#include "common/common_constantes.h"
#include "server/partida/comandos/comandos_juego.h"

Sala::Sala(std::uint32_t id, const std::string& nombre, const std::string& duenio,
           std::uint8_t max_jugadores):
        id(id),
        duenio(duenio),
        nombre(nombre),
        max_jugadores(max_jugadores),
        proximo_id(1),
        cola_comandos(MAX_ACCIONES_PENDIENTES) {}


std::optional<std::uint32_t> Sala::agregar_jugador(const std::string& nombre_personaje,
                                                   const ColaActualizacionPtr& cola,
                                                   EstiloPelo estilo_pelo, const ColorRopa& ropa) {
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
    cola_comandos.push(
            std::make_shared<ComandoCrearJugador>(id_jugador, nombre_personaje, estilo_pelo, ropa));
    return id_jugador;
}
void Sala::quitar_jugador(std::uint32_t id_jugador) {
    {
        std::lock_guard<std::mutex> lock(mtx);
        const auto it = colas_jugadores.find(id_jugador);
        if (it != colas_jugadores.end()) {
            it->second->close();  // despierta al Emisor
            colas_jugadores.erase(it);
        }
    }
    try {
        cola_comandos.push(std::make_shared<ComandoRemoverJugador>(id_jugador));
    } catch (const ClosedQueue&) {
        // la partida termino
    }
}

ComandoPtr Sala::crear_comando(const AccionDeJugador& accion) const {
    return std::visit(
            [this, id = accion.id_jugador](const auto& mensaje) -> ComandoPtr {
                return crear_comando_para(id, mensaje);
            },
            accion.accion);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const IniciarMovimientoMensaje& mensaje) const {
    return std::make_shared<ComandoIniciarMovimiento>(id, mensaje.direccion);
}

ComandoPtr Sala::crear_comando_para(uint32_t id,
                                    const DetenerMovimientoMensaje& /*mensaje*/) const {
    return std::make_shared<ComandoDetenerMovimiento>(id);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const ChatPublicoMensaje& mensaje) const {
    return std::make_shared<ComandoChatPublico>(id, mensaje.texto);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const ChatPrivadoMensaje& mensaje) const {
    return std::make_shared<ComandoChatPrivado>(id, mensaje.destinatario, mensaje.texto);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const OfrecerRegaloMensaje& mensaje) const {
    return std::make_shared<ComandoOfrecerRegalo>(id, mensaje.id_objetivo, mensaje.casillero,
                                                  mensaje.cantidad);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const ResponderRegaloMensaje& mensaje) const {
    return std::make_shared<ComandoResponderRegalo>(id, mensaje.id_objetivo, mensaje.es_aceptado);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const InteractuarMensaje& mensaje) const {
    return std::make_shared<ComandoInteractuar>(id, mensaje.x_tile, mensaje.y_tile);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const DepositarEnCofreMensaje& mensaje) const {
    return std::make_shared<ComandoDepositarEnCofre>(id, mensaje.id_cofre, mensaje.casillero,
                                                     mensaje.cantidad);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const RetirarDeCofreMensaje& mensaje) const {
    return std::make_shared<ComandoRetirarDeCofre>(id, mensaje.id_cofre, mensaje.casillero,
                                                   mensaje.cantidad);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const UsarObjetoMensaje& mensaje) const {
    return std::make_shared<ComandoUsarObjeto>(id, mensaje.casillero, mensaje.x_tile,
                                               mensaje.y_tile);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const IniciarDefensaMensaje& mensaje) const {
    return std::make_shared<ComandoIniciarDefensa>(id, mensaje.casillero);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const DetenerDefensaMensaje& /*mensaje*/) const {
    return std::make_shared<ComandoDetenerDefensa>(id);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const ConfirmarFinDiaMensaje& /*mensaje*/) const {
    return std::make_shared<ComandoConfirmarFinDia>(id);
}

ComandoPtr Sala::crear_comando_para(uint32_t id,
                                    const ConsultarCatalogoMensaje& /*mensaje*/) const {
    return std::make_shared<ComandoConsultarCatalogo>(id);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const ComprarMensaje& mensaje) const {
    return std::make_shared<ComandoComprar>(id, mensaje.item, mensaje.cantidad);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const VenderMensaje& mensaje) const {
    return std::make_shared<ComandoVender>(id, mensaje.item, mensaje.cantidad);
}

ComandoPtr Sala::crear_comando_para(uint32_t /*id*/,
                                    const GenerarCodigoMultiplayerMensaje& /*mensaje*/) const {
    return nullptr;
}


ComandoPtr Sala::crear_comando_para(uint32_t id, const CheatMensaje& mensaje) const {
    return std::make_shared<ComandoCheat>(id, mensaje);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const AgregarASetMensaje& mensaje) const {
    return std::make_shared<ComandoAgregarASet>(id, mensaje.item, mensaje.cantidad);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const ConsultarSetMensaje& /*mensaje*/) const {
    return std::make_shared<ComandoConsultarSet>(id);
}

ComandoPtr Sala::crear_comando_para(uint32_t id, const DormirMensaje& /*mensaje*/) const {
    return std::make_shared<ComandoDormir>(id);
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

// Para que el Juego envie msj a un jugador en particular
void Sala::enviar_a(std::uint32_t id, const MensajeServidor& mensaje) {
    std::lock_guard<std::mutex> lock(mtx);
    enviar_confiable(id, mensaje);
}

// Para que el Juego envie msj a todos los jugadores
void Sala::enviar_a_todos(const MensajeServidor& mensaje) {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<std::uint32_t> ids;  // copia de las claves ids
    ids.reserve(colas_jugadores.size());
    std::transform(colas_jugadores.begin(), colas_jugadores.end(), std::back_inserter(ids),
                   [](const auto& entrada) { return entrada.first; });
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

// si no entra, se descarta a proposito, ej Snapshot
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
    return InfoPartida{id,
                       nombre,
                       duenio,
                       static_cast<std::uint8_t>(colas_jugadores.size()),
                       max_jugadores,
                       es_multiplayer};
}
