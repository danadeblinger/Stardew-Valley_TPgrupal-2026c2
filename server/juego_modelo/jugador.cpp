#include "jugador.h"

#include <algorithm>
#include <limits>

Jugador::Jugador(uint32_t id, const std::string& mapa_inicial, Posicion posicion, const std::string& nombre, uint32_t oro_inicial,
    const ConfigJugador& config, EstiloPelo estilo_pelo):
        Personaje(id, config.vida_inicial, config.danio_espada, posicion, ANCHO_HITBOX_JUGADOR,
                  ALTO_HITBOX_JUGADOR, config.velocidad, COOLDOWN_JUGADOR, RANGO_ACCION_JUGADOR),
        nombre(nombre),
        mapa_actual(mapa_inicial),
        posicion_cama(posicion),
        oro(oro_inicial),
        inventario(INVENTARIO_JUGADOR_CAPACIDAD, APILAMIENTO_MAXIMO),
        energia(config.energia_inicial),
        max_energia(config.energia_inicial),
        esta_defendiendo(false),
        tiempo_acumulado_defensa(0.0),
        durmiendo(false),
        estilo_pelo(estilo_pelo) {
    inventario.guardar(TipoObjeto::PICO, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::REGADERA, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::PALA, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::ESPADA, Calidad::BASE, 1);
}

const std::string& Jugador::get_nombre() const { return nombre; }

EstiloPelo Jugador::get_estilo_pelo() const { return estilo_pelo; }

uint32_t Jugador::get_oro() const { return oro; }

bool Jugador::tiene_poca_energia() const { 
    return energia * PROPORCION_ENERGIA_BAJA <= max_energia;
}

bool Jugador::esta_grave() const { 
    return vida * PROPORCION_VIDA_GRAVE <= max_vida; 
}

bool Jugador::esta_inconsciente() const { 
    return vida == 0 || energia == 0; 
}

const std::string& Jugador::get_mapa() const {return mapa_actual;}

void Jugador::gastar_energia(uint16_t costo) { energia = (costo >= energia) ? 0 : energia - costo; }

void Jugador::iniciar_defensa() { esta_defendiendo = true; }

void Jugador::detener_defensa() {
    esta_defendiendo = false;
    tiempo_acumulado_defensa = 0.0;
}

bool Jugador::get_esta_defendiendo() const { return esta_defendiendo; }

void Jugador::actualizar_defensa(float tiempo_transcurrido) {
    if (!esta_defendiendo) {
        return;
    }
    tiempo_acumulado_defensa += tiempo_transcurrido;
        while (tiempo_acumulado_defensa >= SEGUNDOS_POR_ENERGIA_DEFENSA && esta_defendiendo) {
        tiempo_acumulado_defensa -= SEGUNDOS_POR_ENERGIA_DEFENSA;
        gastar_energia(COSTO_ENERGIA_DEFENSA);
        if (energia == 0) {
            detener_defensa();
        }
    }
}

uint16_t Jugador::get_danio() const {
    return esta_grave() ? static_cast<uint16_t>(danio_ataque / DIVISOR_DANIO_VIDA_GRAVE) : danio_ataque;
}

void Jugador::recibir_danio(uint16_t cantidad) {
    if (esta_inconsciente() || esta_defendiendo) {
        return;
    }

    vida = (cantidad >= vida) ? 0 : vida - cantidad;

    if (esta_inconsciente()) {
        detener_movimiento();
    }
}
std::optional<Casillero> Jugador::retirar_objeto(uint8_t casillero, uint8_t cantidad) {
    return inventario.retirar(casillero, cantidad);
}

bool Jugador::tiene_lugar_para_objeto(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const {
    return inventario.hay_lugar_para(objeto, calidad, cantidad);
}

bool Jugador::guardar_objeto(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) {
    return inventario.guardar(objeto, calidad, cantidad);
}

void Jugador::agregar_oro(uint32_t cantidad) {
    const uint32_t disponible = std::numeric_limits<uint32_t>::max() - oro;
    oro += std::min(cantidad, disponible);
}

void Jugador::quitar_oro(uint32_t cantidad) { oro = (cantidad >= oro) ? 0 : oro - cantidad; }

void Jugador::agregar_vida(uint32_t cantidad) {
    const uint32_t nueva = static_cast<uint32_t>(vida) + cantidad;
    vida = static_cast<uint16_t>(std::min<uint32_t>(nueva, std::numeric_limits<uint16_t>::max()));
}

// Premio del set de pelea, sube un 25% la vida y la energia maximas
void Jugador::mejorar_vida_y_energia() {
    const std::uint32_t mas_vida =
        static_cast<std::uint32_t>(max_vida) * PORCENTAJE_MEJORA_PELEA / DIVISOR_PORCENTAJE;
    const std::uint32_t mas_energia =
        static_cast<std::uint32_t>(max_energia) * PORCENTAJE_MEJORA_PELEA / DIVISOR_PORCENTAJE;
    max_vida = static_cast<std::uint16_t>(max_vida + mas_vida);
    vida = static_cast<std::uint16_t>(vida + mas_vida);
    max_energia = static_cast<std::uint16_t>(max_energia + mas_energia);
    energia = static_cast<std::uint16_t>(energia + mas_energia);
}

void Jugador::quitar_vida(uint32_t cantidad) {
    const uint32_t actual = vida;
    vida = (cantidad >= actual) ? 0 : static_cast<uint16_t>(actual - cantidad);
    if (esta_inconsciente()) {
        detener_movimiento();
    }
}

void Jugador::agregar_energia(uint32_t cantidad) {
    const uint32_t nueva = static_cast<uint32_t>(energia) + cantidad;
    energia = static_cast<uint16_t>(
            std::min<uint32_t>(nueva, std::numeric_limits<uint16_t>::max()));
}

void Jugador::quitar_energia(uint32_t cantidad) {
    gastar_energia(static_cast<uint16_t>( std::min<uint32_t>(cantidad, std::numeric_limits<uint16_t>::max())));
    if (esta_inconsciente()) {
        detener_movimiento();
    }
}

Posicion Jugador::calcular_proxima_posicion(float delta_time) {
    if (!esta_moviendo || esta_inconsciente()) {
        return hitbox.get_posicion();
    }
    const float v = tiene_poca_energia() ? velocidad / DIVISOR_VELOCIDAD_ENERGIA_BAJA : velocidad;
    return hitbox.get_posicion().trasladar(direccion, v * delta_time);
}


void Jugador::usar_herramienta(const Herramienta& herramienta, uint16_t tile_x, uint16_t tile_y,
                               MundoMapa& mundo, ResultadoAccionCliente& resultado) {
    if (esta_inconsciente())
        return;
    if (!puede_realizar_accion()) {
        return;
    }

    uint16_t pos_x = tile_x * TAMANIO_TILE;
    uint16_t pos_y = tile_y * TAMANIO_TILE;
    const Hitbox zona(Posicion(pos_x, pos_y), TAMANIO_TILE, TAMANIO_TILE);

    if (!esta_al_alcance(zona)) {
        resultado.a_jugador(
                id, MensajeChat{TipoChat::ERROR, "ERROR", "Estás demasiado lejos para actuar."});
        return;
    }
    if (!esta_moviendo) {
        orientar_hacia(zona.get_centro());
    }

    if (!herramienta.usar(*this, zona, mundo, resultado)) {
        return;
    }

    resultado.a_mapa(mapa_actual, AccionRealizadaMensaje{id, herramienta.accion(), direccion});

    gastar_energia(COSTO_ENERGIA_POR_ACCION);
    if (esta_inconsciente()) {
        detener_movimiento();
    }
    reiniciar_cooldown();
}

void Jugador::hablar_con(uint32_t id_npc) { npc_actual = id_npc; }

void Jugador::dejar_de_hablar() { npc_actual.reset(); }

std::optional<uint32_t> Jugador::get_npc_actual() const { return npc_actual; }

void Jugador::cambiar_mapa(const std::string& nuevo_mapa, const Posicion& nueva_posicion) {
    mapa_actual = nuevo_mapa;
    mover_a(nueva_posicion);
    npc_actual.reset();
}

std::optional<Casillero> Jugador::get_objeto_usado(uint8_t casillero) const {
    return inventario.obtener(casillero);
}

JugadorDTO Jugador::get_jugador_dto() const {
    Posicion pos = hitbox.get_posicion();

    return JugadorDTO{id, pos.get_x(), pos.get_y(), mapa_actual, direccion, esta_moviendo,
        vida, energia, oro, max_vida, max_energia, esta_inconsciente(), esta_grave(),
        estilo_pelo};

}

InventarioDTO Jugador::get_inventario_dto() const { return inventario.get_dto(); }

bool Jugador::gastar_oro(uint32_t cantidad) {
    if (cantidad > oro) {
        return false;
    }
    oro -= cantidad;
    return true;
}

// Recupera todo solo si durmio en la cama. Si cayo inconsciente o no durmio, la mitad
void Jugador::despertar() {
    const bool descanso_completo = durmiendo && !esta_inconsciente();
    vida = descanso_completo ? max_vida : max_vida / DIVISOR_RECUPERACION_INCONSCIENTE;
    energia = descanso_completo ? max_energia : max_energia / DIVISOR_RECUPERACION_INCONSCIENTE;
    durmiendo = false;
    esta_defendiendo = false;
    tiempo_acumulado_defensa = 0.0;
    detener_movimiento();
    npc_actual.reset();
}

void Jugador::establecer_posicion_cama(const Posicion& posicion) {
    posicion_cama = posicion;
}

const Posicion& Jugador::get_posicion_cama() const { return posicion_cama; }


void Jugador::cargar_datos(const DataJugador& datos) {
    vida = datos.vida;
    energia = datos.energia;
    estilo_pelo = datos.estilo_pelo;
    inventario.cargar_desde(datos.inventario);
}

DataJugador Jugador::obtener_data() const {
    const Posicion pos = hitbox.get_posicion();
    return DataJugador{
        nombre,mapa_actual, pos.get_x(), pos.get_y(), oro, vida, energia,
        inventario.get_dto(), estilo_pelo};
}
void Jugador::dormir() {
    durmiendo = true;
    detener_movimiento();
    detener_defensa();
}

bool Jugador::esta_durmiendo() const { return durmiendo; }
