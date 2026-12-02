#include "panel_chat.h"

#include <sstream>
#include <stdexcept>
#include <utility>

#include "common/common_constantes.h"

PanelChat::PanelChat(SDL2pp::Renderer& renderizador):
        renderizador(renderizador), fuente(RUTA_FUENTE, CHAT_TAMANIO_FUENTE), escribiendo(false) {}

bool PanelChat::esta_escribiendo() const { return escribiendo; }

SDL2pp::Color PanelChat::color_de(TipoChat tipo) const {
    switch (tipo) {
        case TipoChat::PUBLICO:
            return COLOR_BLANCO;
        case TipoChat::PRIVADO:
            return COLOR_CHAT_PRIVADO;
        case TipoChat::NPC:
        case TipoChat::COMPRA:
        case TipoChat::VENTA:
            return COLOR_CHAT_NPC;
        case TipoChat::ERROR:
            return COLOR_CHAT_ERROR;
        case TipoChat::SISTEMA:
        case TipoChat::SET_COMPLETADO:
            return COLOR_CHAT_SISTEMA;
        default:
            throw std::invalid_argument("Tipo de chat desconocido");
    }
}

std::string PanelChat::formatear(const MensajeChat& mensaje) const {
    if (mensaje.tipo == TipoChat::ERROR) {
        return mensaje.texto;
    }
    return mensaje.emisor + ": " + mensaje.texto;
}

// divide el texto en renglones por cada \n y cada renglon en lineas que entren en el panel
std::vector<std::string> PanelChat::dividir_en_lineas(const std::string& texto) const {

    std::vector<std::string> resultado;
    std::istringstream renglones(texto);
    std::string renglon;

    while (std::getline(renglones, renglon)) {
        const std::vector<std::string> partes = cortar_renglon(renglon);
        resultado.insert(resultado.end(), partes.begin(), partes.end());
    }

    return resultado;
}

// Se corta solo en espacios, asi nunca se parte una letra a la mitad
std::vector<std::string> PanelChat::cortar_renglon(const std::string& renglon) const {
    std::vector<std::string> partes;
    std::istringstream palabras(renglon);
    std::string palabra;
    std::string actual;

    while (palabras >> palabra) {
        if (!actual.empty() && actual.size() + 1 + palabra.size() > CHAT_MAX_CARACTERES_LINEA) {
            partes.push_back(actual);
            actual.clear();
        }
        if (!actual.empty()) {
            actual += " ";
        }
        actual += palabra;
    }

    if (!actual.empty()) {  // SDLttf falla si le pasamos un texto vacio
        partes.push_back(actual);
    }

    return partes;
}

void PanelChat::agregar_mensaje(const MensajeChat& mensaje) {
    const SDL2pp::Color color = color_de(mensaje.tipo);
    for (const std::string& texto: dividir_en_lineas(formatear(mensaje))) {
        lineas.push_back(
                LineaChat{SDL2pp::Texture(renderizador, fuente.RenderUTF8_Blended(texto, color)),
                          CHAT_SEGUNDOS_VISIBLE});
        if (lineas.size() > CHAT_MAX_LINEAS_GUARDADAS) {
            lineas.pop_front();
        }
    }
}

void PanelChat::abrir() {
    escribiendo = true;
    entrada.clear();
    SDL_StartTextInput();
    SDL_FlushEvent(SDL_TEXTINPUT);
}

void PanelChat::cerrar() {
    escribiendo = false;
    entrada.clear();
    SDL_StopTextInput();
}

void PanelChat::agregar_texto(const std::string& texto) {
    if (entrada.size() + texto.size() <= CHAT_MAX_CARACTERES_ENTRADA) {
        entrada += texto;
    }
}

void PanelChat::borrar_ultimo_caracter() {
    while (!entrada.empty()) {
        const unsigned char ultimo = static_cast<unsigned char>(entrada.back());
        entrada.pop_back();
        if ((ultimo & UTF8_MASCARA_BYTE) != UTF8_BYTE_CONTINUACION) {
            break;
        }
    }
}

std::optional<AccionCliente> PanelChat::enviar_entrada() {
    const ResultadoParseoChat resultado = parser.parsear(entrada);
    cerrar();
    if (!resultado.error.empty()) {
        agregar_mensaje(MensajeChat{TipoChat::ERROR, "ERROR", resultado.error});
    }
    return resultado.accion;
}

std::optional<AccionCliente> PanelChat::procesar_evento(const SDL_Event& evento,
                                                        bool puede_abrirse) {
    // cuando se presiona la tecla t se ejecuta el start text input
    if (!escribiendo) {
        if (puede_abrirse && evento.type == SDL_KEYDOWN && !evento.key.repeat &&
            evento.key.keysym.sym == SDLK_t) {
            abrir();
        }
        return std::nullopt;
    }

    if (evento.type == SDL_TEXTINPUT) {
        agregar_texto(evento.text.text);
        return std::nullopt;
    }

    if (evento.type != SDL_KEYDOWN) {
        return std::nullopt;
    }

    switch (evento.key.keysym.sym) {
        case SDLK_BACKSPACE:
            borrar_ultimo_caracter();
            return std::nullopt;
        case SDLK_ESCAPE:
            cerrar();
            return std::nullopt;
        case SDLK_RETURN:
            return enviar_entrada();
        default:
            return std::nullopt;
    }
}

// avanza en tiempo
void PanelChat::avanzar(float segundos) {
    for (LineaChat& linea: lineas) {
        if (linea.segundos_restantes > 0) {
            linea.segundos_restantes -= segundos;
        }
    }
}

std::size_t PanelChat::cantidad_a_mostrar() const {
    std::size_t cantidad = 0;
    for (auto it = lineas.rbegin(); it != lineas.rend() && cantidad < CHAT_MAX_LINEAS_VISIBLES;
         ++it) {
        if (!escribiendo && it->segundos_restantes <= 0) {
            break;
        }
        ++cantidad;
    }
    return cantidad;
}

// Se vuelve a renderizar solo cuando cambia el texto
void PanelChat::actualizar_textura_entrada() {
    const std::string visible = std::string(CHAT_PREFIJO_ENTRADA) + entrada + CHAT_CURSOR;
    if (visible == entrada_renderizada) {
        return;
    }
    textura_entrada.emplace(renderizador, fuente.RenderUTF8_Blended(visible, COLOR_BLANCO));
    entrada_renderizada = visible;
}

void PanelChat::dibujar_fondo(int y, int alto) {
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(
            SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b, ALPHA_FONDO_CHAT));
    renderizador.FillRect(SDL2pp::Rect(CHAT_MARGEN - CHAT_RELLENO_FONDO, y - CHAT_RELLENO_FONDO,
                                       CHAT_ANCHO_PANEL, alto + 2 * CHAT_RELLENO_FONDO));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);
}

void PanelChat::dibujar() {
    const std::size_t cantidad = cantidad_a_mostrar();

    if (cantidad == 0 && !escribiendo) {
        return;
    }

    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const int base = ventana.y - CHAT_ALTURA_BASE;
    const int alto_total =
            static_cast<int>(cantidad) * CHAT_ALTO_LINEA + (escribiendo ? CHAT_ALTO_LINEA : 0);
    const int y_inicial = base - alto_total;

    dibujar_fondo(y_inicial, alto_total);

    // recorre las lineas mas recientes que deben mostrarse en pantalla
    for (std::size_t i = 0; i < cantidad; ++i) {
        LineaChat& linea = lineas[lineas.size() - cantidad + i];  // calcula el indice
        const SDL2pp::Point tamanio = linea.textura.GetSize();
        renderizador.Copy(
                linea.textura, SDL2pp::NullOpt,
                SDL2pp::Rect(CHAT_MARGEN, y_inicial + static_cast<int>(i) * CHAT_ALTO_LINEA,
                             tamanio.x, tamanio.y));
    }

    // renderizado de la barra de entrada de txt
    if (escribiendo) {
        actualizar_textura_entrada();
        const SDL2pp::Point tamanio = textura_entrada->GetSize();
        renderizador.Copy(*textura_entrada, SDL2pp::NullOpt,
                          SDL2pp::Rect(CHAT_MARGEN, base - CHAT_ALTO_LINEA, tamanio.x, tamanio.y));
    }
}
