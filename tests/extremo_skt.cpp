#include "tests/extremo_skt.h"

#include <array>
#include <utility>

#include <sys/socket.h>

#include "tests/constantes_test.h"

ExtremoSkt::ExtremoSkt(Socket&& socket): socket(std::move(socket)) {}

void ExtremoSkt::escribir(const Bytes& bytes) {
    socket.sendall(bytes.data(), static_cast<unsigned int>(bytes.size()));
}

void ExtremoSkt::cerrar() { socket.shutdown(SHUT_RDWR); }

// recvsome devuelve 0 cuando el otro extremo cierra y ahí se termina el loop
Bytes ExtremoSkt::leer_todo() {
    Bytes todo;
    std::array<std::uint8_t, TAMANIO_LECTURA> parte{};
    int leidos = socket.recvsome(parte.data(), TAMANIO_LECTURA);
    while (leidos > 0) {
        todo.insert(todo.end(), parte.begin(), parte.begin() + leidos);
        leidos = socket.recvsome(parte.data(), TAMANIO_LECTURA);
    }
    return todo;
}
