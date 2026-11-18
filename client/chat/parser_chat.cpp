#include "parser_chat.h"

#include <limits>

#include "common/common_constantes.h"

ResultadoParseoChat ParserChat::parsear(const std::string& linea) const {
    std::istringstream palabras(linea);
    std::string primera;
    
    if (!(palabras >> primera)) {
        return ResultadoParseoChat{}; 
    }

    if (primera.front() == PREFIJO_COMANDO_CHAT) {
        return parsear_comando(primera.substr(1), palabras);
    }

    if (primera.front() == PREFIJO_CHAT_PRIVADO) {
        return parsear_privado(primera.substr(1), palabras);
    }

    return parsear_publico(primera, palabras);
}

ResultadoParseoChat ParserChat::parsear_privado(const std::string& destinatario,
    std::istringstream& palabras) const {
    
    ResultadoParseoChat resultado;
    std::string texto;
    std::getline(palabras >> std::ws, texto);

    if (destinatario.empty() || texto.empty()) {
        resultado.error = MSG_USO_CHAT_PRIVADO;
        return resultado;
    }

    resultado.accion = ChatPrivadoMensaje{destinatario, texto};
    return resultado;
}

ResultadoParseoChat ParserChat::parsear_publico(const std::string& primera_palabra,
    std::istringstream& palabras) const {

    std::string resto;
    std::getline(palabras, resto); // conserva los espacios 
    ResultadoParseoChat resultado;
    resultado.accion = ChatPublicoMensaje{primera_palabra + resto};
    return resultado;
}

ResultadoParseoChat ParserChat::parsear_comando(const std::string& nombre,
    std::istringstream& palabras) const {

    if (nombre == CMD_COMPRAR || nombre == CMD_VENDER) {
        return parsear_compra_o_venta(nombre == CMD_COMPRAR, palabras);
    }

    ResultadoParseoChat resultado;

    if (nombre == CMD_CONSULTAR_CATALOGO) {
        resultado.accion = ConsultarCatalogoMensaje{};
    } else {
        resultado.error = MSG_COMANDO_DESCONOCIDO;
    }
    return resultado;
}

ResultadoParseoChat ParserChat::parsear_compra_o_venta(bool es_compra,
    std::istringstream& palabras) const {

    ResultadoParseoChat resultado;
    const auto datos = leer_item_y_cantidad(palabras);

    if (!datos) {
        resultado.error = es_compra ? MSG_USO_COMPRAR : MSG_USO_VENDER;
        return resultado;
    }

    if (es_compra) {
        resultado.accion = ComprarMensaje{datos->first, datos->second};
    } else {
        resultado.accion = VenderMensaje{datos->first, datos->second};
    }

    return resultado;
}

std::optional<std::pair<std::string, std::uint8_t>> ParserChat::leer_item_y_cantidad(
        std::istringstream& palabras) const {
    
    std::string item;
    
    if (!(palabras >> item)) {
        return std::nullopt;
    }

    unsigned int cantidad = CANTIDAD_POR_DEFECTO;
    std::string texto_cantidad;
    
    if (palabras >> texto_cantidad) {
        std::istringstream numero(texto_cantidad);
        if (!(numero >> cantidad) || !numero.eof()) {
            return std::nullopt;
        }
    }

    if (cantidad == 0 || cantidad > std::numeric_limits<std::uint8_t>::max()) {
        return std::nullopt;
    }

    return std::make_pair(item, static_cast<std::uint8_t>(cantidad));
}
