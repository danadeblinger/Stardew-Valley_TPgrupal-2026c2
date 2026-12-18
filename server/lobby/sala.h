#ifndef SALA_H
#define SALA_H

#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "common/common_mensajes.h"
#include "common/common_queue.h"
#include "server/partida/comandos/comando.h"

#include "accion_de_jugador.h"
#include "cola_actualizacion.h"

class Sala {
private:
    uint32_t id;
    const std::string duenio;
    const std::string nombre;
    const std::uint8_t max_jugadores;
    mutable std::mutex mtx;
    std::uint32_t proximo_id;
    std::optional<std::uint32_t> codigo;
    std::map<std::uint32_t, ColaActualizacionPtr> colas_jugadores;
    Queue<ComandoPtr> cola_comandos;

    ComandoPtr crear_comando(const AccionDeJugador& accion) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const IniciarMovimientoMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const DetenerMovimientoMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const ChatPublicoMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const ChatPrivadoMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const OfrecerRegaloMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const ResponderRegaloMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const InteractuarMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const DepositarEnCofreMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const RetirarDeCofreMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const UsarObjetoMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const IniciarDefensaMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const DetenerDefensaMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const ConfirmarFinDiaMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const ConsultarCatalogoMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const ComprarMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const VenderMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id,
                                  const GenerarCodigoMultiplayerMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const CheatMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const AgregarASetMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const ConsultarSetMensaje& mensaje) const;

    ComandoPtr crear_comando_para(std::uint32_t id, const DormirMensaje& mensaje) const;

    void enviar_confiable(std::uint32_t id, const MensajeServidor& mensaje);  // requiere mtx tomado

public:
    Sala(std::uint32_t id, const std::string& nombre, const std::string& duenio,
         std::uint8_t max_jugadores);

    std::optional<std::uint32_t> agregar_jugador(const std::string& nombre_personaje,
                                                 const ColaActualizacionPtr& cola,
                                                 EstiloPelo estilo_pelo,
                                                 const ColorRopa& ropa = ColorRopa{});

    void quitar_jugador(std::uint32_t id);

    void encolar_accion(const AccionDeJugador& accion);

    std::optional<ComandoPtr> sacar_comando();

    void enviar_a(std::uint32_t id, const MensajeServidor& mensaje);

    void enviar_a_todos(const MensajeServidor& mensaje);

    void enviar_descartable_a(std::uint32_t id, const MensajeServidor& mensaje);

    void cerrar();

    void establecer_codigo(std::uint32_t codigo);

    std::optional<std::uint32_t> obtener_codigo() const;

    InfoPartida obtener_info() const;
};


#endif
