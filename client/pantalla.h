#ifndef PANTALLA_H
#define PANTALLA_H

#include <queue>
#include <vector>
#include <cstdint>
#include <string>
#include <vector>

#include "common/common_dtos.h"
#include "common/common_mensajes.h"

enum class TipoPantalla : std::uint8_t {
    NINGUNA = 0x00,
    SALIR = 0x01,
    TITULO = 0x02,
    JUEGO = 0x03,
    NUEVA_PARTIDA = 0x04,
    UNIRSE_PARTIDA = 0x05,
};
class Pantalla {
protected:
    //para que todas las ventanas usen el mismo nombre y tamaño inicial
    static constexpr const char* NOMBRE_VENTANA = "Stardew Valley";
    static constexpr int ANCHO_VENTANA = 768;
    static constexpr int ALTO_VENTANA = 512;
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
