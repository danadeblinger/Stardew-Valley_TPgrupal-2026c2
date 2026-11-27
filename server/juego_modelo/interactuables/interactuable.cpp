#include "interactuable.h"

#include "server/juego_modelo/jugador.h"

Interactuable::Interactuable(uint32_t id, TipoInteractuable tipo, TipoObjeto subtipo,
                             bool bloquea_paso, Hitbox hitbox):
        id(id), tipo(tipo), subtipo(subtipo), bloquea_paso(bloquea_paso), hitbox(hitbox) {}

uint32_t Interactuable::get_id() const { return id; }

TipoInteractuable Interactuable::get_tipo() const { return tipo; }

TipoObjeto Interactuable::get_subtipo() const { return subtipo; }

bool Interactuable::bloquea() const { return bloquea_paso; }

const Hitbox& Interactuable::get_hitbox() const { return hitbox; }

EstadoObjeto Interactuable::get_estado() const { return EstadoObjeto::ETAPA_0; }

void Interactuable::actualizar(float, MundoMapa&, const std::unordered_map<uint32_t, Jugador>&, ResultadoAccionCliente&) {}

void Interactuable::al_terminar_dia(ResultadoAccionCliente&) {}

bool Interactuable::debe_ser_eliminado() const { return false; }

bool Interactuable::regar(Jugador&, ResultadoAccionCliente&) { return false; }

bool Interactuable::picar(Jugador&, ResultadoAccionCliente&) { return false; }

void Interactuable::cuidar(Jugador&, ResultadoAccionCliente&) {}

void Interactuable::recibir_deposito(Jugador& jugador, uint8_t, uint8_t,
        ResultadoAccionCliente& resultado) {
                resultado.a_jugador(jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR", "Eso no es un cofre."});
}
void Interactuable::entregar_retiro(Jugador& jugador, uint8_t, uint8_t,
        ResultadoAccionCliente& resultado) {
        resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::ERROR, "ERROR", "Eso no es un cofre."});
}

uint16_t Interactuable::danio_actual() const { return 0; }

bool Interactuable::registrar_golpe(uint32_t) { return false; }

std::optional<AnimalDTO> Interactuable::get_animal_dto() const { return std::nullopt; }

std::optional<IdSet> Interactuable::get_set() const { return std::nullopt; }

bool Interactuable::responde_a_herramienta(TipoObjeto) const { return false; }

void Interactuable::consultar_catalogo(Jugador& jugador, const Mercado&, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::ERROR, "ERROR", "Eso no es un comerciante."});
}
void Interactuable::comprar(Jugador& jugador, const std::string&, uint8_t,
        const Mercado& mercado, ResultadoAccionCliente& resultado) {
                consultar_catalogo(jugador, mercado, resultado);
}
void Interactuable::vender(Jugador& jugador, const std::string&, uint8_t,
        const Mercado& mercado, ResultadoAccionCliente& resultado) {
                consultar_catalogo(jugador, mercado, resultado);
}

bool Interactuable::obtener_punto_aparicion_de(const std::string& , Posicion&)const {return false;}

TipoObjeto Interactuable::get_tipo_para_cliente() const { return subtipo; }

Direccion Interactuable::get_orientacion() const { return Direccion::ARRIBA; }
