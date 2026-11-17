#include <exception>
#include <iostream>
#include <string>

#include "common/common_constantes.h"

#include "cliente.h"

int main(int argc, char* argv[]) {
    if (argc != CLIENTE_ARGC) {
        std::cerr << "Uso: " << argv[0] << " <hostname> <servicename>\n";
        return 1;
    }
    try {
        Cliente cliente(argc, argv, argv[1], argv[2]);
        cliente.ejecutar();

    } catch (const std::exception& error) {
        std::cerr << "Error del cliente: " << error.what() << '\n';
        return 1;

    } catch (...) {
        std::cerr << "Error desconocido del cliente\n";
        return 1;
    }
    return 0;
}
