#ifndef RESULTADO_ACCION_CLIENTE_H
#define RESULTADO_ACCION_CLIENTE_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/common_mensajes.h"

#include "envio_resultado.h"

class ResultadoAccionCliente {
private:
    std::vector<EnvioResultado> envios;
    bool guardar_partida = false;

public:
    void a_jugador(std::uint32_t id, MensajeServidor mensaje);
    void a_todos(MensajeServidor mensaje);
    void a_mapa(const std::string& nombre_mapa, MensajeServidor mensaje);

    void envio_mensaje_a(std::uint32_t id, TipoChat tipo, const std::string& emisor,
                         const std::string& texto);
    void envio_error_a(std::uint32_t id, const std::string& texto);
    void envio_error_a(std::uint32_t id, const std::string& emisor, const std::string& texto);
    void envio_accion_en_mapa_a(std::uint32_t id_personaje, const std::string& nombre_mapa,
                                AccionAnimada accion, Direccion direccion);

    const std::vector<EnvioResultado>& get_envios() const;
    void realizar_guardado_partida();
    bool partida_debe_guardarse() const;
};

#endif
