#include "servidor.h"

#include "common/common_constantes.h"
#include "common/common_socket.h"

Servidor::Servidor(const std::string& puerto):
        registro_objetos(),
        configuracion(RUTA_CONFIG_JUEGO),
        catalogo_mundos(RUTA_DIRECTORIO_MUNDOS, configuracion.get_max_jugadores()),
        lobby(catalogo_mundos, registro_objetos, configuracion),
        aceptador(Socket(puerto.c_str()), lobby) {}

void Servidor::ejecutar() {
    aceptador.start();
    consola.esperar_salida();
    aceptador.stop();
    aceptador.join();
}
