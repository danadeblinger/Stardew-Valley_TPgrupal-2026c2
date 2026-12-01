#include "cofres.h"

#include "common/common_mensajes.h"
#include "server/juego_modelo/entidades/jugador.h"

Cofres::Cofres(ObjetosMundo& objetos): objetos(objetos), siguiente_id(INICIO_ID_COFRE) {}

uint32_t Cofres::agregar(const Hitbox& hitbox, const std::string& duenio) {
    const uint32_t id = siguiente_id++;
    cofres.try_emplace(id, duenio);
    ObjetoMundo obj{id, TipoObjeto::COFRE, hitbox, true};
    obj.clickeable = this;
    objetos.agregar(obj);
    return id;
}

void Cofres::cargar(const Hitbox& hitbox, const DataCofre& data) {
    const uint32_t id = agregar(hitbox, data.duenio);
    cofres.at(id).cargar_data(data);
}

Cofre* Cofres::buscar_al_alcance(uint32_t id, const Jugador& jugador,
                                 ResultadoAccionCliente& resultado) {
    const auto it = cofres.find(id);
    const ObjetoMundo* obj = objetos.buscar(id);
    if (it == cofres.end() || obj == nullptr) {
        resultado.envio_error_a(jugador.get_id(), MSG_COFRE_NO_EXISTE);
        return nullptr;
    }
    if (!jugador.esta_al_alcance(obj->hitbox)) {
        resultado.envio_error_a(jugador.get_id(), MSG_COFRE_LEJOS);
        return nullptr;
    }
    return &it->second;
}

void Cofres::interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) {
    const auto it = cofres.find(id);
    if (it == cofres.end()) {
        return;
    }
    if (!it->second.pertenece_a(jugador.get_nombre())) {
        resultado.envio_error_a(jugador.get_id(), MSG_COFRE_AJENO);
        return;
    }
    resultado.a_jugador(jugador.get_id(), CofreAbiertoMensaje{it->second.get_dto(id)});
}

void Cofres::depositar(uint32_t id, Jugador& jugador, uint8_t casillero, uint8_t cantidad,
                       ResultadoAccionCliente& resultado) {
    Cofre* cofre = buscar_al_alcance(id, jugador, resultado);
    if (cofre == nullptr) {
        return;
    }
    if (!cofre->pertenece_a(jugador.get_nombre())) {
        resultado.envio_error_a(jugador.get_id(), MSG_COFRE_AJENO);
        return;
    }
    const std::optional<Casillero> retirado = jugador.get_objeto_usado(casillero);
    if (!retirado || cantidad == 0 || cantidad > retirado->cantidad) {
        resultado.envio_error_a(jugador.get_id(), MSG_COFRE_CASILLERO_INVALIDO);
        return;
    }
    if (!cofre->hay_lugar_para(retirado->objeto, retirado->calidad, cantidad)) {
        resultado.envio_error_a(jugador.get_id(), MSG_COFRE_LLENO);
        return;
    }
    jugador.retirar_objeto(casillero, cantidad);
    cofre->guardar(jugador.get_nombre(), retirado->objeto, retirado->calidad, cantidad);

    resultado.a_jugador(jugador.get_id(), CofreAbiertoMensaje{cofre->get_dto(id)});
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
}

void Cofres::retirar_a(uint32_t id, Jugador& jugador, uint8_t casillero, uint8_t cantidad,
                       ResultadoAccionCliente& resultado) {
    Cofre* cofre = buscar_al_alcance(id, jugador, resultado);
    if (cofre == nullptr) {
        return;
    }
    if (!cofre->pertenece_a(jugador.get_nombre())) {
        resultado.envio_error_a(jugador.get_id(), MSG_COFRE_AJENO);
        return;
    }
    const std::optional<Casillero> retirado = cofre->obtener(casillero);
    if (!retirado || cantidad == 0 || cantidad > retirado->cantidad) {
        resultado.envio_error_a(jugador.get_id(), MSG_COFRE_RETIRO_INVALIDO);
        return;
    }
    if (!jugador.tiene_lugar_para_objeto(retirado->objeto, retirado->calidad, cantidad)) {
        resultado.envio_error_a(jugador.get_id(), MSG_INVENTARIO_LLENO);
        return;
    }
    cofre->retirar(jugador.get_nombre(), casillero, cantidad);
    jugador.guardar_objeto(retirado->objeto, retirado->calidad, cantidad);

    resultado.a_jugador(jugador.get_id(), CofreAbiertoMensaje{cofre->get_dto(id)});
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
}

void Cofres::cargar_cofres(const std::vector<DataCofre>& datos) {
    for (const DataCofre& data: datos) {
        cargar(Hitbox(Posicion(data.x, data.y), TAMANIO_TILE, TAMANIO_TILE), data);
    }
}

std::vector<DataCofre> Cofres::obtener_datos() const {
    std::vector<DataCofre> datos;
    for (const auto& [id, cofre]: cofres) {
        const ObjetoMundo* obj = objetos.buscar(id);
        if (obj != nullptr) {
            datos.push_back(cofre.obtener_data(obj->hitbox));
        }
    }
    return datos;
}
