#include "parser_chat.h"

#include <algorithm>
#include <cctype>
#include <limits>
#include <stdexcept>

#include "common/common_constantes.h"

ParserChat::ParserChat():
        acciones_cheat{{CMD_CHEAT_AGREGAR, AccionCheat::AGREGAR},
                       {CMD_CHEAT_QUITAR, AccionCheat::QUITAR},
                       {CMD_CHEAT_COMPLETAR, AccionCheat::COMPLETAR},
                       {CMD_CHEAT_CUIDAR, AccionCheat::CUIDAR}},

        recursos_cheat{{CHEAT_ORO, ObjetivoCheat::ORO},
                       {CHEAT_VIDA, ObjetivoCheat::VIDA},
                       {CHEAT_ENERGIA, ObjetivoCheat::ENERGIA},
                       {CHEAT_ENERGIA_CON_TILDE, ObjetivoCheat::ENERGIA}},

        objetivos_cheat{{AccionCheat::AGREGAR, recursos_cheat},
                        {AccionCheat::QUITAR, recursos_cheat},
                        {AccionCheat::COMPLETAR,
                         {{CHEAT_PELEA, ObjetivoCheat::SET_PELEA},
                          {CHEAT_MINERALES, ObjetivoCheat::SET_MINERALES},
                          {CHEAT_CULTIVOS, ObjetivoCheat::SET_CULTIVOS},
                          {CHEAT_ANIMALES, ObjetivoCheat::SET_ANIMALES},
                          {CHEAT_DINERO, ObjetivoCheat::SET_DINERO},
                          {CHEAT_TODOS, ObjetivoCheat::TODOS_LOS_SETS},
                          {CHEAT_NIVEL, ObjetivoCheat::NIVEL_MAZMORRA},
                          {CHEAT_DIA, ObjetivoCheat::DIA}}},
                        {AccionCheat::CUIDAR,
                         {{CHEAT_CULTIVOS, ObjetivoCheat::GRANJA_CULTIVOS},
                          {CHEAT_ANIMALES, ObjetivoCheat::GRANJA_ANIMALES}}}} {}

bool ParserChat::necesita_cantidad(AccionCheat accion) const {
    return accion == AccionCheat::AGREGAR || accion == AccionCheat::QUITAR;
}

bool ParserChat::es_numero(const std::string& texto) const {
    return !texto.empty() && std::all_of(texto.begin(), texto.end(),
                                         [](unsigned char c) { return std::isdigit(c) != 0; });
}

std::uint32_t ParserChat::leer_cantidad(std::istringstream& palabras) const {
    std::string texto;
    if (!(palabras >> texto) || !es_numero(texto)) {
        throw std::invalid_argument(MSG_CANTIDAD_INVALIDA);
    }

    const std::size_t inicio = texto.find_first_not_of('0');
    if (inicio == std::string::npos) {
        throw std::invalid_argument(MSG_CANTIDAD_INVALIDA);
    }

    const std::string digitos = texto.substr(inicio);
    const std::string mensaje_maximo =
            std::string(MSG_CANTIDAD_MAXIMA) + std::to_string(CANTIDAD_MAXIMA_CHAT) + ".";

    if (digitos.size() > std::to_string(CANTIDAD_MAXIMA_CHAT).size()) {
        throw std::invalid_argument(mensaje_maximo);
    }

    const std::uint32_t valor = static_cast<std::uint32_t>(std::stoul(digitos));
    if (valor > CANTIDAD_MAXIMA_CHAT) {
        throw std::invalid_argument(mensaje_maximo);
    }

    return valor;
}

ResultadoParseoChat ParserChat::parsear_cheat(const std::string& nombre,
                                              std::istringstream& palabras) const {
    ResultadoParseoChat resultado;

    const auto accion = acciones_cheat.find(nombre);
    if (accion == acciones_cheat.end()) {  // si no existe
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
        try {
            cheat.cantidad = leer_cantidad(palabras);
        } catch (const std::invalid_argument& error) {
            resultado.error = error.what();
            return resultado;
        }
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
        return parsear_comando(primera.substr(1), palabras);  // pasamos sin el prefijo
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
    std::getline(palabras >> std::ws, texto);  // Lee omitiendo espacios en blanco iniciales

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
    std::getline(palabras, resto);  // conserva los espacios
    ResultadoParseoChat resultado;
    resultado.accion = ChatPublicoMensaje{primera_palabra + resto};
    return resultado;
}

ResultadoParseoChat ParserChat::parsear_comando(const std::string& nombre,
                                                std::istringstream& palabras) const {

    if (nombre == CMD_COMPRAR || nombre == CMD_VENDER) {
        return parsear_compra_o_venta(nombre == CMD_COMPRAR, palabras);
    }
    if (nombre == CMD_AGREGAR_SET) {
        return parsear_agregar_set(palabras);
    }
    ResultadoParseoChat resultado;

    if (nombre == CMD_CONSULTAR_CATALOGO) {
        resultado.accion = ConsultarCatalogoMensaje{};
    } else if (nombre == CMD_CODIGO) {
        resultado.accion = GenerarCodigoMultiplayerMensaje{};
    } else if (nombre == CMD_CONSULTAR_SET) {
        resultado.accion = ConsultarSetMensaje{};
    } else {
        resultado.error = MSG_COMANDO_DESCONOCIDO;
    }
    return resultado;
}

ResultadoParseoChat ParserChat::parsear_agregar_set(std::istringstream& palabras) const {
    ResultadoParseoChat resultado;
    std::string item;
    if (!(palabras >> item)) {
        resultado.error = MSG_USO_AGREGAR_SET;
        return resultado;
    }
    try {
        const std::uint32_t cantidad = leer_cantidad(palabras);
        resultado.accion = AgregarASetMensaje{item, static_cast<std::uint16_t>(cantidad)};
    } catch (const std::invalid_argument& error) {
        resultado.error = error.what();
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
    std::string texto;
    std::getline(palabras >> std::ws, texto);
    if (texto.empty()) {
        return std::nullopt;
    }
    unsigned int cantidad = CANTIDAD_POR_DEFECTO;
    std::string item = texto;
    const std::size_t posicion = texto.find_last_of(' ');
    if (posicion != std::string::npos) {
        const std::string posible_cantidad = texto.substr(posicion + 1);
        std::istringstream numero(posible_cantidad);

        if (numero >> cantidad && numero.eof()) {
            item = texto.substr(0, posicion);
        }
    }
    if (item.empty() || cantidad == 0 || cantidad > std::numeric_limits<std::uint8_t>::max()) {
        return std::nullopt;
    }
    return std::make_pair(item, static_cast<std::uint8_t>(cantidad));
}
