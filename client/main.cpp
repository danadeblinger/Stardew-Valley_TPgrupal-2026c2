#include <exception>
#include <iostream>

#include "common/common_constantes.h"
#include "cliente.h"

int main(int argc, char* argv[]) {
    if (argc != ARGC_CLIENTE) {
        std::cerr << "Uso: " << argv[0] << "\n";
        return 1;
    }
    try {
        Cliente Cliente("localhost", "8080");
        Cliente.ejecutar();
    } catch (const std::exception& error) {
        std::cerr << "Error del servidor: " << error.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Error desconocido del servidor\n";
        return 1;
    }
    return 0;
}