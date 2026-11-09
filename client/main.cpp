#include <exception>
#include <iostream>
#include <string>

#include "common/common_constantes.h"
#include "cliente.h"

int main(int argc, char* argv[]) {
    bool unirse_a_partida = false;
    if (argc > 2) {
        std::cerr << "Uso: " << argv[0] << " [unirse]\n";
        return 1;
    }
    if (argc == 2) {
        if (std::string(argv[1]) != "unirse") {
            std::cerr << "Argumento desconocido. " << "Usar: unirse\n";
            return 1;
        }
        unirse_a_partida = true;
    }
    try {
        Cliente cliente("localhost", "8080");
        cliente.ejecutar(unirse_a_partida);

    } catch (const std::exception& error) {
        std::cerr << "Error del servidor: " << error.what() << '\n';
        return 1;

    } catch (...) {
        std::cerr << "Error desconocido del servidor\n";
        return 1;
    }
    return 0;
}