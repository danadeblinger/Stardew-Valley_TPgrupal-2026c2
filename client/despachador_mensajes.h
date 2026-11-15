#ifndef DESPACHADOR_MENSAJES_H
#define DESPACHADOR_MENSAJES_H

#include <cstdint>

#include "common/common_mensajes.h"
#include "pantalla.h"

// Recibe un MensajeServidor y llama al método de la pantalla que corresponde
class DespachadorMensajes {
private:
    Pantalla& pantalla;
    const std::uint32_t id_jugador_local;

public:
    DespachadorMensajes(Pantalla& pantalla, std::uint32_t id_jugador_local);
    
    void operator()(const JuegoSnapshot& snapshot) const;
    void operator()(const AccionRealizadaMensaje& mensaje) const;
    void operator()(const InventarioActualizadoMensaje& mensaje) const;
    void operator()(const ObjetoAgregadoMensaje& mensaje) const;
    void operator()(const ObjetoActualizadoMensaje& mensaje) const;
    void operator()(const ObjetoEliminadoMensaje& mensaje) const;
    void operator()(const FinDiaMensaje& mensaje) const;
    void operator()(const MensajeChat& mensaje) const;

    // Cualquier otro mensaje todavia no se usa en la pantalla
    template <typename OtroMensaje>
    void operator()(const OtroMensaje&) const {}
};

#endif
