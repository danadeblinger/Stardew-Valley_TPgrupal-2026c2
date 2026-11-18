#include "parser_chat.h"

#include "common/common_constantes.h"

ResultadoParseoChat ParserChat::parsear(const std::string& linea) const {
    std::istringstream palabras(linea);
    std::string primera;

    if (!(palabras >> primera)) {
        return ResultadoParseoChat{}; 
    }
    
    if (primera.front() == PREFIJO_COMANDO_CHAT) {
        ResultadoParseoChat resultado;
        resultado.error = MSG_SIN_COMANDOS;
        return resultado;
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
    std::getline(palabras, resto);  // conserva los espacios q escribio el usuario
    ResultadoParseoChat resultado;
    resultado.accion = ChatPublicoMensaje{primera_palabra + resto};
    return resultado;
    
}
