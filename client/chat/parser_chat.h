#ifndef PARSER_CHAT_H
#define PARSER_CHAT_H

#include <cstdint>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>

#include "common/common_mensajes.h"

// Resultado de interpretar una linea escrita en el chat
struct ResultadoParseoChat {
    std::optional<AccionCliente> accion;  // nullopt si no hay nada para enviar
    std::string error;                    // vacio si la linea estaba bien
};

// Interpreta una cadena de txt y la traduce al Struct AccionCliente que se le manda al server
class ParserChat {
private:
    const std::map<std::string, AccionCheat> acciones_cheat;
    const std::map<std::string, ObjetivoCheat> recursos_cheat;
    const std::map<AccionCheat, std::map<std::string, ObjetivoCheat>> objetivos_cheat;

    ResultadoParseoChat parsear_privado(const std::string& destinatario,
                                        std::istringstream& palabras) const;

    ResultadoParseoChat parsear_publico(const std::string& primera_palabra,
                                        std::istringstream& palabras) const;

    ResultadoParseoChat parsear_comando(const std::string& nombre,
                                        std::istringstream& palabras) const;

    ResultadoParseoChat parsear_compra_o_venta(bool es_compra, std::istringstream& palabras) const;

    std::optional<std::pair<std::string, std::uint8_t>> leer_item_y_cantidad(
            std::istringstream& palabras) const;

    ResultadoParseoChat parsear_agregar_set(std::istringstream& palabras) const;

    ResultadoParseoChat parsear_cheat(const std::string& nombre,
                                      std::istringstream& palabras) const;

    bool necesita_cantidad(AccionCheat accion) const;

    bool es_numero(const std::string& texto) const;

    std::uint32_t leer_cantidad(std::istringstream& palabras) const;

public:
    ParserChat();
    ResultadoParseoChat parsear(const std::string& linea) const;
};

#endif
