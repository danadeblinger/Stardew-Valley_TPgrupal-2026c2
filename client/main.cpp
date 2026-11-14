#include <exception>
#include <iostream>
#include <string>

#include "cliente.h"

int main(int argc, char* argv[]) {
    try {
        Cliente cliente(argc, argv, "localhost", "8080");
        cliente.ejecutar();

    } catch (const std::exception& error) {
        std::cerr << "Error del servidor: " << error.what() << '\n';
        return 1;

    } catch (...) {
        std::cerr << "Error desconocido del servidor\n";
        return 1;
    }
    return 0;
}