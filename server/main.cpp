#include <exception>
#include <iostream>

#include "common/common_constantes.h"

#include "servidor.h"

int main(int argc, const char* const argv[]) {
    if (argc != ARGC_SERVIDOR) {
        std::cerr << "Uso: " << argv[0] << " <puerto>\n";
        return 1;
    }
    try {
        Servidor servidor(argv[1]);
        servidor.ejecutar();
    } catch (const std::exception& error) {
        std::cerr << "Error del servidor: " << error.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Error desconocido del servidor\n";
        return 1;
    }
    return 0;
}
