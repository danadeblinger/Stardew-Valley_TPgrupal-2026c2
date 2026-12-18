#!/usr/bin/env python3
"""Agrega el color de remera y pantalon. Correr UNA vez desde la raiz del repo."""
import re
import sys

C = []  # (archivo, texto viejo, texto nuevo, veces)


def c(archivo, viejo, nuevo, veces=1):
    C.append((archivo, viejo, nuevo, veces))


def despues(archivo, ancla, agregado, veces=1):
    c(archivo, ancla, ancla + "\n" + agregado, veces)


def ultimo_param(archivo, ancla, param, fin=")", veces=1):
    """Agrega un parametro antes del parentesis que cierra el ancla."""
    assert ancla.endswith(fin)
    c(archivo, ancla, ancla[:-len(fin)] + ", " + param + fin, veces)


DECL = "const ColorRopa& ropa = ColorRopa{}"
DEF = "const ColorRopa& ropa"

# ---- common ----
c("common/common_constantes.h", "enum class EstiloPelo",
  '#include "color_ropa.h"\n\nenum class EstiloPelo')
despues("common/common_mensajes.h", "EstiloPelo estilo_pelo = EstiloPelo::LONG;",
        "ColorRopa ropa;")
despues("common/common_dtos.h", "EstiloPelo estilo_pelo;", "ColorRopa ropa;")

# ---- protocolo ----
f = "client/protocolo_cliente.cpp"
despues(f, "enviar_uint8(static_cast<std::uint8_t>(pedido.estilo_pelo));",
        "enviar_uint8(pedido.ropa.remera);\nenviar_uint8(pedido.ropa.pantalon);", 2)
despues(f, "jugador.estilo_pelo = static_cast<EstiloPelo>(recibir_uint8());",
        "jugador.ropa.remera = recibir_uint8();\njugador.ropa.pantalon = recibir_uint8();")
f = "server/red/protocolo_servidor.cpp"
despues(f, "(pelo < CANTIDAD_ESTILOS_PELO) ? static_cast<EstiloPelo>(pelo) : EstiloPelo::LONG;",
        "pedido.ropa.remera = ColorRopa::validar(recibir_uint8());\n"
        "pedido.ropa.pantalon = ColorRopa::validar(recibir_uint8());", 2)
despues(f, "enviar_uint8(static_cast<std::uint8_t>(jugador.estilo_pelo));",
        "enviar_uint8(jugador.ropa.remera);\nenviar_uint8(jugador.ropa.pantalon);")

# ---- lobby del servidor ----
f = "server/red/client_handler.cpp"
ultimo_param(f, "pedido.nombre_mundo, cola_actualizacion))", "pedido.ropa", "))")
ultimo_param(f, "pedido.estilo_pelo, cola_actualizacion))", "pedido.ropa", "))")

f = "server/lobby/monitor_lobby.h"
ultimo_param(f, "EstiloPelo estilo_pelo, const ColaActualizacionPtr& cola);", DECL, ");", 3)
ultimo_param(f, "const std::string& nombre_mundo,\nconst ColaActualizacionPtr& cola);", DECL, ");")

f = "server/lobby/monitor_lobby.cpp"
ultimo_param(f, "Sala& sala, const std::string& nombre_personaje,\nEstiloPelo estilo_pelo,\n"
             "const ColaActualizacionPtr& cola)", DEF)
ultimo_param(f, "sala.agregar_jugador(nombre_personaje, cola, estilo_pelo)", "ropa")
ultimo_param(f, "const std::string& nombre_mundo,\nconst ColaActualizacionPtr& cola)", DEF)
ultimo_param(f, "unir_a(partida.obtener_sala(), nombre_personaje, estilo_pelo, cola)", "ropa")
ultimo_param(f, "MonitorLobby::unirse(uint32_t id_partida,\nconst std::string& nombre_personaje,\n"
             "EstiloPelo estilo_pelo,\nconst ColaActualizacionPtr& cola)", DEF)
ultimo_param(f, "unir_a(it->second.obtener_sala(), nombre_personaje, estilo_pelo, cola)", "ropa")
ultimo_param(f, "MonitorLobby::unirse_por_codigo(uint32_t codigo,\n"
             "const std::string& nombre_personaje,\nEstiloPelo estilo_pelo,\n"
             "const ColaActualizacionPtr& cola)", DEF)
ultimo_param(f, "return unirse(id_partida, nombre_personaje, estilo_pelo, cola);", "ropa", ");")

ultimo_param("server/lobby/sala.h",
             "const ColaActualizacionPtr& cola,\nEstiloPelo estilo_pelo);", DECL, ");")
f = "server/lobby/sala.cpp"
ultimo_param(f, "const ColaActualizacionPtr& cola,\nEstiloPelo estilo_pelo)", DEF)
ultimo_param(f, "std::make_shared<ComandoCrearJugador>(id_jugador, nombre_personaje, estilo_pelo)",
             "ropa")

# ---- comandos y modelo ----
f = "server/partida/comandos/comandos_juego.h"
despues(f, "const EstiloPelo estilo_pelo;", "const ColorRopa ropa;")
ultimo_param(f, "ComandoCrearJugador(uint32_t id_jugador, const std::string& nombre_personaje,\n"
             "EstiloPelo estilo_pelo);", DECL, ");")
f = "server/partida/comandos/comandos_juego.cpp"
ultimo_param(f, "EstiloPelo estilo_pelo):", DEF, "):")
c(f, "estilo_pelo(estilo_pelo) {}", "estilo_pelo(estilo_pelo), ropa(ropa) {}")
ultimo_param(f, "juego.crear_jugador(id_jugador, nombre_personaje, estilo_pelo)", "ropa")

f = "server/juego_modelo/juego.h"
ultimo_param(f, "Jugador& crear_jugador_nuevo(uint32_t id_jugador, "
             "const std::string& nombre_personaje,\nEstiloPelo estilo_pelo);", DECL, ");")
ultimo_param(f, "ResultadoAccionCliente crear_jugador(uint32_t id_jugador, "
             "const std::string& nombre_personaje,\nEstiloPelo estilo_pelo);", DECL, ");")
f = "server/juego_modelo/juego.cpp"
ultimo_param(f, "Juego::crear_jugador_nuevo(uint32_t id_jugador, "
             "const std::string& nombre_personaje,\nEstiloPelo estilo_pelo)", DEF)
despues(f, "nombre_personaje, oro_inicial, config.get_jugador(), estilo_pelo);\n"
        "Jugador& jugador = insercion.first->second;", "jugador.set_ropa(ropa);")
ultimo_param(f, "Juego::crear_jugador(uint32_t id_jugador,\n"
             "const std::string& nombre_personaje,\nEstiloPelo estilo_pelo)", DEF)
ultimo_param(f, "crear_jugador_nuevo(id_jugador, nombre_personaje, estilo_pelo);", "ropa", ");")

f = "server/juego_modelo/entidades/jugador.h"
c(f, "EstiloPelo estilo_pelo;\nvoid detener_si_inconsciente();",
  "EstiloPelo estilo_pelo;\nColorRopa ropa;\nvoid detener_si_inconsciente();")
despues(f, "EstiloPelo get_estilo_pelo() const;",
        "void set_ropa(const ColorRopa& nueva) { ropa = nueva; }")
f = "server/juego_modelo/entidades/jugador.cpp"
c(f, "esta_grave(), estilo_pelo};", "esta_grave(), estilo_pelo, ropa};")
despues(f, "estilo_pelo = datos.estilo_pelo;", "ropa = datos.ropa;")
c(f, "inventario.get_dto(),\nestilo_pelo};", "inventario.get_dto(),\nestilo_pelo, ropa};")

# ---- guardado ----
despues("server/persistencia/datos_persistencia.h",
        "EstiloPelo estilo_pelo = EstiloPelo::LONG;", "ColorRopa ropa{};")
f = "server/persistencia/gestor_persistencia.cpp"
despues(f, 'parser.guardar_int64(tabla, "estilo_pelo", '
        'static_cast<std::uint8_t>(jugador.estilo_pelo));',
        'parser.guardar_int64(tabla, "color_remera", jugador.ropa.remera);\n'
        'parser.guardar_int64(tabla, "color_pantalon", jugador.ropa.pantalon);')
despues(f, "(pelo < CANTIDAD_ESTILOS_PELO) ? static_cast<EstiloPelo>(pelo) : EstiloPelo::LONG;",
        'jugador.ropa.remera = ColorRopa::validar(parser.leer_uint16(tabla, "color_remera", 0));\n'
        'jugador.ropa.pantalon = ColorRopa::validar(parser.leer_uint16(tabla, "color_pantalon", 0));')

# ---- cliente: lobby ----
for f, fin in (("client/servicio_lobby.h", "0"), ("client/cliente.h", "override")):
    cola = " = 0;" if fin == "0" else " override;"
    ultimo_param(f, "const std::string& nombre_mundo)" + cola, DECL, ")" + cola)
    ultimo_param(f, "EstiloPelo estilo_pelo)" + cola, DECL, ")" + cola)
f = "client/cliente.cpp"
ultimo_param(f, "std::uint8_t max_jugadores, const std::string& nombre_mundo)", DEF)
ultimo_param(f, "Cliente::unirse(std::uint32_t codigo, const std::string& nombre_personaje,\n"
             "EstiloPelo estilo_pelo)", DEF)
despues(f, "pedido.estilo_pelo = estilo_pelo;", "pedido.ropa = ropa;", 2)

ultimo_param("client/pantallas/pantalla_crear_partida.cpp",
             "this->estilo_elegido, MAX_JUGADORES,\nnombre_mundo)", "this->ropa_elegida")
ultimo_param("client/pantallas/pantalla_unirse_a_partida.cpp",
             "this->lobby.unirse(codigo, nombre_personaje, this->estilo_elegido)",
             "this->ropa_elegida")

# ---- cliente: dibujo dentro del juego ----
f = "client/sprites/entidades/jugador_visual.h"
despues(f, "EstiloPelo estilo;", "ColorRopa ropa;")
despues(f, "EstiloPelo get_estilo_pelo();", "ColorRopa get_ropa() const { return ropa; }")
despues("client/sprites/entidades/jugador_visual.cpp", "estilo = dto.estilo_pelo;",
        "ropa = dto.ropa;")

despues("client/sprites/base/hoja_sprites.h",
        "std::optional<int> frames_explicitos = std::nullopt);",
        "HojaSprites(SDL2pp::Renderer& renderizador, SDL2pp::Texture&& textura_lista, int frames);")
c("client/sprites/base/hoja_sprites.cpp", "int HojaSprites::get_cantidad_frames() const",
  """HojaSprites::HojaSprites(SDL2pp::Renderer& renderizador, SDL2pp::Texture&& textura_lista,
                         int frames):
        renderizador(renderizador),
        textura(std::move(textura_lista)),
        ancho_frame(textura.GetWidth() / frames),
        alto_frame(textura.GetHeight()),
        cantidad_frames(frames) {}

int HojaSprites::get_cantidad_frames() const""")

f = "client/sprites/entidades/catalogo_sprites_jugador.h"
despues(f, "std::map<EstadoJugador, HojaSprites> herramientas;",
        "SDL2pp::Renderer& renderer;\nstd::map<int, HojaSprites> cuerpos_pintados;")
despues(f, "HojaSprites& get_cuerpo(EstadoJugador estado);",
        "HojaSprites& get_cuerpo(EstadoJugador estado, const ColorRopa& ropa);")
f = "client/sprites/entidades/catalogo_sprites_jugador.cpp"
c(f, "CatalogoSpritesJugador::CatalogoSpritesJugador(SDL2pp::Renderer& renderizador) {",
  "CatalogoSpritesJugador::CatalogoSpritesJugador(SDL2pp::Renderer& renderizador):\n"
  "        renderer(renderizador) {")
c(f, "HojaSprites& CatalogoSpritesJugador::get_herramienta(EstadoJugador estado)",
  """// Las hojas pintadas se crean la primera vez que se usan y quedan guardadas
HojaSprites& CatalogoSpritesJugador::get_cuerpo(EstadoJugador estado, const ColorRopa& ropa) {
    if (ropa.remera == 0 && ropa.pantalon == 0) {
        return get_cuerpo(estado);
    }
    const int clave = (static_cast<int>(estado) * CANTIDAD_COLORES_ROPA + ropa.remera) *
                              CANTIDAD_COLORES_ROPA +
                      ropa.pantalon;
    const auto it = cuerpos_pintados.find(clave);
    if (it != cuerpos_pintados.end()) {
        return it->second;
    }
    const DescriptorSprite d = describir(estado);
    SDL2pp::Surface original(ruta_capa(d, CAPA_CUERPO));
    SDL_Surface* convertida =
            SDL_ConvertSurfaceFormat(original.Get(), SDL_PIXELFORMAT_RGBA32, 0);
    if (convertida == nullptr) {
        throw std::runtime_error(SDL_GetError());
    }
    SDL2pp::Surface pintada(convertida);
    for (int y = 0; y < convertida->h; ++y) {
        Uint8* fila = static_cast<Uint8*>(convertida->pixels) + y * convertida->pitch;
        for (int x = 0; x < convertida->w; ++x) {
            Uint8* pixel = fila + x * 4;
            paleta_ropa::recolorear(pixel[0], pixel[1], pixel[2], ropa);
        }
    }
    return cuerpos_pintados
            .try_emplace(clave, renderer, SDL2pp::Texture(renderer, pintada), d.frames)
            .first->second;
}

HojaSprites& CatalogoSpritesJugador::get_herramienta(EstadoJugador estado)""")
c("client/sprites/entidades/renderizador_jugadores.cpp",
  "cuerpo.dibujar(frame, en_pantalla, ESCALA_MUNDO, espejar);",
  "catalogo.get_cuerpo(estado, visual.get_ropa())\n"
  "        .dibujar(frame, en_pantalla, ESCALA_MUNDO, espejar);")

# ---- tests del protocolo (ahora viajan 2 bytes mas) ----
c("tests/test_snapshot.cpp", "0x00, // estilo_pelo",
  "0x00, // estilo_pelo\n0x00, // color_remera\n0x00, // color_pantalon")
c("tests/test_crear_partida.cpp", "'n', 'a', 0x02, 2,", "'n', 'a', 0x02, 0x00, 0x00, 2,", 2)
c("tests/test_unirse.cpp", "'n', 'a', 0x02}", "'n', 'a', 0x02, 0x00, 0x00}", 2)
c("tests/test_errores.cpp", "'a', 'n', 'a', 0x00,\nOP_LISTAR",
  "'a', 'n', 'a', 0x00, 0x00, 0x00,\nOP_LISTAR")


def patron(texto):
    return r"\s*".join(re.escape(t) for t in re.findall(r"\w+|[^\w\s]", texto))


def main():
    archivos, errores = {}, []
    with open("common/common_constantes.h", encoding="utf-8") as fh:
        if "color_ropa.h" in fh.read():
            sys.exit("Los cambios ya estaban aplicados. No se toco nada.")
    for archivo, viejo, nuevo, veces in C:
        if archivo not in archivos:
            with open(archivo, encoding="utf-8", newline="") as fh:
                archivos[archivo] = fh.read()
        texto = archivos[archivo]
        matches = list(re.finditer(patron(viejo), texto))
        if len(matches) != veces:
            errores.append(f"{archivo}: esperaba {veces}, encontre {len(matches)}:\n    {viejo}")
            continue
        for m in reversed(matches):
            inicio = texto.rfind("\n", 0, m.start()) + 1
            sangria = re.match(r"[ \t]*", texto[inicio:]).group()
            reemplazo = nuevo.replace("\n", "\n" + sangria)
            texto = texto[:m.start()] + reemplazo + texto[m.end():]
        archivos[archivo] = texto
    if errores:
        sys.exit("No se modifico NINGUN archivo. Pasame esto:\n" + "\n".join(errores))
    for archivo, texto in archivos.items():
        with open(archivo, "w", encoding="utf-8", newline="") as fh:
            fh.write(texto)
    print(f"Listo: {len(archivos)} archivos modificados.")


main()
