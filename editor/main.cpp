#include <exception>
#include <iostream>
#include <string>

#include "common/common_constantes.h"

#include "editor.h"

int main(int argc, char* argv[]) {
    if (argc != EDITOR_ARGC) {
        std::cerr << "el editor no recibe parametros"
                  << "\n";
        return 1;
    }
    try {
        Editor editor(argc, argv);
        editor.ejecutar();
    } catch (const std::exception& error) {
        std::cerr << "Error del cliente: " << error.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Error desconocido del cliente\n";
        return 1;
    }
    return 0;
}
