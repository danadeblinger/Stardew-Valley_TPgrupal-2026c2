#ifndef PANTALLA_H
#define PANTALLA_H

#include <queue>
#include <vector>
#include <cstdint>
#include <string>
#include <vector>

#include "common/common_dtos.h"
#include "common/common_mensajes.h"
#include "common/common_constantes.h"

enum class TipoPantalla : std::uint8_t {
    NINGUNA = 0x00,
    SALIR = 0x01,
    TITULO = 0x02,
    JUEGO = 0x03,
    CREAR_PARTIDA = 0x04,
    UNIRSE_A_PARTIDA = 0x05,
    NUEVA_PARTIDA = 0x06,
    UNIRSE_PARTIDA = 0x07,
};

class Pantalla {
protected:
    static constexpr const char* NOMBRE_VENTANA = "Stardew Valley";
    static constexpr const int ANCHO_VENTANA = 800;
    static constexpr const int ALTO_VENTANA = 600;
public:
    Pantalla() = default;
    Pantalla(const Pantalla&) = delete;
    Pantalla& operator=(const Pantalla&) = delete;

    virtual TipoPantalla pedido_cambio_pantalla() const = 0;

    virtual std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) = 0;

    virtual void dibujar() = 0;

    virtual void actualizar_animales(const std::vector<AnimalDTO>&) {}

    virtual ~Pantalla() = default;
};

#endif
