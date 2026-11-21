#include "parser_chat.h"

#include <limits>

#include "common/common_constantes.h"

ParserChat::ParserChat():
    acciones_cheat{
        {CMD_CHEAT_AGREGAR, AccionCheat::AGREGAR},
        {CMD_CHEAT_QUITAR, AccionCheat::QUITAR},
        {CMD_CHEAT_COMPLETAR, AccionCheat::COMPLETAR},
        {CMD_CHEAT_CUIDAR, AccionCheat::CUIDAR}},
    
    recursos_cheat{
        {CHEAT_ORO, ObjetivoCheat::ORO},
        {CHEAT_VIDA, ObjetivoCheat::VIDA},
        {CHEAT_ENERGIA, ObjetivoCheat::ENERGIA},
        {CHEAT_ENERGIA_CON_TILDE, ObjetivoCheat::ENERGIA}},
    
    objetivos_cheat{
        {AccionCheat::AGREGAR, recursos_cheat},
        {AccionCheat::QUITAR, recursos_cheat},
        {AccionCheat::COMPLETAR,
            {{CHEAT_PELEA, ObjetivoCheat::SET_PELEA},
            {CHEAT_MINERALES, ObjetivoCheat::SET_MINERALES},
            {CHEAT_CULTIVOS, ObjetivoCheat::SET_CULTIVOS},
            {CHEAT_ANIMALES, ObjetivoCheat::SET_ANIMALES},
            {CHEAT_NIVEL, ObjetivoCheat::NIVEL_MAZMORRA}}},
        {AccionCheat::CUIDAR,
            {{CHEAT_CULTIVOS, ObjetivoCheat::GRANJA_CULTIVOS},
            {CHEAT_ANIMALES, ObjetivoCheat::GRANJA_ANIMALES}}}} {}

bool ParserChat::necesita_cantidad(AccionCheat accion) const {
    return accion == AccionCheat::AGREGAR || accion == AccionCheat::QUITAR;
}

// Se lee como int64 para rechazar negativos y ceros
std::optional<std::uint32_t> ParserChat::leer_cantidad(std::istringstream& palabras) const {
    std::string texto;

    if (!(palabras >> texto)) {
        return std::nullopt;
    }
    
    std::istringstream numero(texto);
    std::int64_t valor = 0;
    
    if (!(numero >> valor) || !numero.eof() || valor <= 0 ||
        valor > std::numeric_limits<std::uint32_t>::max()) {
        return std::nullopt;
    }
    
    return static_cast<std::uint32_t>(valor);
}

ResultadoParseoChat ParserChat::parsear_cheat(const std::string& nombre, std::istringstream& palabras) const {
    ResultadoParseoChat resultado;

    const auto accion = acciones_cheat.find(nombre);
    if (accion == acciones_cheat.end()) {
        resultado.error = MSG_CHEAT_DESCONOCIDO;
        return resultado;
    }

    std::string nombre_objetivo;
    palabras >> nombre_objetivo;
    const std::map<std::string, ObjetivoCheat>& objetivos = objetivos_cheat.at(accion->second);
    const auto objetivo = objetivos.find(nombre_objetivo);

    if (objetivo == objetivos.end()) {
        resultado.error = MSG_USO_CHEAT;
        return resultado;
    }

    CheatMensaje cheat;
    cheat.accion = accion->second;
    cheat.objetivo = objetivo->second;

    if (necesita_cantidad(cheat.accion)) {
        const std::optional<std::uint32_t> cantidad = leer_cantidad(palabras);
        if (!cantidad) {
            resultado.error = MSG_USO_CHEAT;
            return resultado;
        }
        cheat.cantidad = *cantidad;
    }

    resultado.accion = cheat;
    return resultado;
}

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

    if (primera.front() == PREFIJO_CHEAT_CHAT) {
        return parsear_cheat(primera.substr(1), palabras);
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
