#include "servidor.h"

#include "common/common_constantes.h"
#include "common/common_socket.h"

Servidor::Servidor(const std::string& puerto):
        catalogo_tiles(),
        gestor_mapas(RUTA_DIRECTORIO_MAPAS, catalogo_tiles),
        registro_objetos(),
        configuracion(RUTA_CONFIG_JUEGO),
        lobby(gestor_mapas, registro_objetos, configuracion),
        aceptador(Socket(puerto.c_str()), lobby) {}

void Servidor::ejecutar() {
    aceptador.start();
    consola.esperar_salida();
    aceptador.stop();
    aceptador.join();
}
