#ifndef PARSER_CHAT_H
#define PARSER_CHAT_H

#include <optional>
#include <sstream>
#include <string>

#include "common/common_mensajes.h"

// Resultado de interpretar una linea escrita en el chat
struct ResultadoParseoChat {
    std::optional<AccionCliente> accion;  // nullopt si no hay nada para enviar
    std::string error;  // vacio si la linea estaba bien
};

// Traduce lo que escribe el usuario a la accion que se le manda al server
class ParserChat {
private:
    ResultadoParseoChat parsear_privado(const std::string& destinatario,
        std::istringstream& palabras) const;
    ResultadoParseoChat parsear_publico(const std::string& primera_palabra,
        std::istringstream& palabras) const;

public:
    ParserChat() = default;
    ResultadoParseoChat parsear(const std::string& linea) const;
};

#endif
