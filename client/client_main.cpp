#include <iostream>
#include <exception>

#include "cliente.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <host> <puerto>\n";
        return 1;
    }

    try {
        Cliente cliente(argv[1], argv[2]);

        std::cout << "Cliente conectado al servidor.\n";
    } catch (const std::exception&) {
        std::cerr << "Error de conexion" << '\n';
        return 1;
    }

    return 0;
}