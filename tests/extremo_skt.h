#ifndef EXTREMO_SKT_H
#define EXTREMO_SKT_H

#include <cstdint>
#include <vector>

#include "common/common_socket.h"

using Bytes = std::vector<std::uint8_t>;

// Extremo de una conexion sin  el protocolo
class ExtremoSkt {
private:
    Socket socket;

public:
    explicit ExtremoSkt(Socket&& socket);
    void escribir(const Bytes& bytes);
    void cerrar();

    // Lee todo hasta que el otro extremo cierre. 
    // El otro lado se tiene que cerrar antes con apagar(), si no esta func se queda esperando
    Bytes leer_todo();
};

#endif
