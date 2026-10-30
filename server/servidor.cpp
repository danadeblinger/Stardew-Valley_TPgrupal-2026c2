#include "servidor.h"

#include "common/common_constantes.h"
#include "common/common_socket.h"

Servidor::Servidor(const std::string& puerto):
    lobby(RUTA_MAPA_POR_DEFECTO), 
    aceptador(Socket(puerto.c_str()), 
    lobby) {}

void Servidor::ejecutar() {
    aceptador.start();
    consola.esperar_salida();
    aceptador.stop();
    aceptador.join();
}
