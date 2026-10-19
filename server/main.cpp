#include <iostream>
#include <string>
#include <exception>

#include "server.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Uso: " << argv[0] << " <puerto>\n";
        return 1;
    }

    try {
        const std::string puerto = argv[1];
        Server server(puerto);
        server.run();
    } catch(const std::exception& e) {
        std::cerr << "Error del server: " << e.what() << "\n";
        return 1;
    }
    return 0;
}