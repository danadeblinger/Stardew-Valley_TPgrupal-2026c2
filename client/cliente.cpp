#include "client.h"

Cliente::Cliente(const char* hostname, const char* puerto)
    : protocolo(Socket(hostname, puerto)) {}
