#include "centro_comunitario.h"

#include <algorithm>
#include <numeric>
#include <optional>
#include <utility>

#include "server/juego_modelo/entidades/jugador.h"

CentroComunitario::CentroComunitario(const RegistroObjetos& registro): registro(registro) {
    sets.push_back(armar_set_cultivos());
    sets.push_back(armar_set_metales());
    sets.push_back(armar_set_animales());
    sets.push_back(armar_set_pelea());
    sets.push_back(armar_set_dinero());
}

RequisitoSet CentroComunitario::crear_requisito(TipoObjeto objeto, bool exige_calidad_alta,
                                                std::uint32_t requerido) const {
    std::string nombre = registro[objeto].nombre;
    if (exige_calidad_alta) {
        nombre += SUFIJO_CALIDAD_ALTA;
    }
    return RequisitoSet{nombre, objeto, exige_calidad_alta, requerido, 0};
}

SetComunitario CentroComunitario::armar_set_cultivos() const {
    return SetComunitario{IdSet::CULTIVOS,
                          NOMBRE_SET_CULTIVOS,
                          {crear_requisito(TipoObjeto::FRUTILLA, true, SET_CULTIVO_REQUERIDO),
                           crear_requisito(TipoObjeto::CEBOLLA_VERDEO, true, SET_CULTIVO_REQUERIDO),
                           crear_requisito(TipoObjeto::PAPA, true, SET_CULTIVO_REQUERIDO),
                           crear_requisito(TipoObjeto::CALABAZA, true, SET_CULTIVO_REQUERIDO)},
                          false};
}

SetComunitario CentroComunitario::armar_set_metales() const {
    return SetComunitario{
            IdSet::METALES,
            NOMBRE_SET_METALES,
            {crear_requisito(TipoObjeto::CARBON, false, SET_CARBON_REQUERIDO),
             crear_requisito(TipoObjeto::LAPISLAZULI, false, SET_LAPISLAZULI_REQUERIDO),
             crear_requisito(TipoObjeto::PLATA, false, SET_PLATA_REQUERIDA),
             crear_requisito(TipoObjeto::ORO, false, SET_ORO_REQUERIDO)},
            false};
}

SetComunitario CentroComunitario::armar_set_animales() const {
    return SetComunitario{IdSet::ANIMALES,
                          NOMBRE_SET_ANIMALES,
                          {crear_requisito(TipoObjeto::LECHE, false, SET_LECHE_REQUERIDA),
                           crear_requisito(TipoObjeto::HUEVO, false, SET_HUEVOS_REQUERIDOS)},
                          false};
}

SetComunitario CentroComunitario::armar_set_pelea() const {
    return SetComunitario{
            IdSet::PELEA,
            NOMBRE_SET_PELEA,
            {RequisitoSet{REQ_PELEA_ESQUELETOS, TipoObjeto::NINGUNO, false,
                          PELEA_ESQUELETOS_REQUERIDOS, 0},
             RequisitoSet{REQ_PELEA_VAMPIROS, TipoObjeto::NINGUNO, false, PELEA_VAMPIROS_REQUERIDOS,
                          0},
             RequisitoSet{REQ_PELEA_ORCOS, TipoObjeto::NINGUNO, false, PELEA_ORCOS_REQUERIDOS, 0},
             RequisitoSet{REQ_PELEA_CALAVERAS, TipoObjeto::NINGUNO, false,
                          PELEA_CALAVERAS_REQUERIDAS, 0}},
            false};
}

SetComunitario CentroComunitario::armar_set_dinero() const {
    return SetComunitario{
            IdSet::DINERO,
            NOMBRE_SET_DINERO,
            {RequisitoSet{REQ_MONEDAS, TipoObjeto::NINGUNO, false, SET_MONEDAS_REQUERIDAS, 0}},
            false};
}

SetComunitario& CentroComunitario::get_set(IdSet id) {
    return sets.at(static_cast<std::size_t>(id));
}

const SetComunitario& CentroComunitario::get_set(IdSet id) const {
    return sets.at(static_cast<std::size_t>(id));
}

RequisitoSet* CentroComunitario::buscar_requisito(SetComunitario& set, TipoObjeto objeto) {
    const auto it = std::find_if(
            set.requisitos.begin(), set.requisitos.end(),
            [objeto](const RequisitoSet& requisito) { return requisito.objeto == objeto; });
    return it == set.requisitos.end() ? nullptr : &(*it);
}


// Saca del inventario solo las unidades que sirven y no mas de las que faltan
std::uint32_t CentroComunitario::donar_desde_inventario(Jugador& jugador, RequisitoSet& requisito,
                                                        std::uint32_t cantidad) {
    const std::uint32_t faltante = requisito.requerido - requisito.progreso;
    const std::uint8_t a_retirar = static_cast<std::uint8_t>(std::min(cantidad, faltante));
    const Calidad calidad_minima =
            requisito.exige_calidad_alta ? Calidad::INCREIBLE : Calidad::BASE;

    const std::vector<Casillero> retirados =
            jugador.retirar_objetos(requisito.objeto, a_retirar, calidad_minima);

    const std::uint32_t donado =
            std::accumulate(retirados.begin(), retirados.end(), std::uint32_t{0},
                            [](std::uint32_t total, const Casillero& retirado) {
                                return total + retirado.cantidad;
                            });

    requisito.progreso += donado;
    return donado;
}


void CentroComunitario::revisar_completo(SetComunitario& set) {
    set.completo = std::all_of(set.requisitos.begin(), set.requisitos.end(),
                               [](const RequisitoSet& requisito) {
                                   return requisito.progreso >= requisito.requerido;
                               });
}

std::uint32_t CentroComunitario::donar_objeto(Jugador& jugador, IdSet id, TipoObjeto objeto,
                                              std::uint32_t cantidad) {
    SetComunitario& set = get_set(id);
    RequisitoSet* requisito = buscar_requisito(set, objeto);

    if (set.completo || requisito == nullptr || objeto == TipoObjeto::NINGUNO) {
        return 0;
    }

    const std::uint32_t donado = donar_desde_inventario(jugador, *requisito, cantidad);
    revisar_completo(set);
    return donado;
}

std::uint32_t CentroComunitario::donar_monedas(Jugador& jugador, std::uint32_t cantidad) {
    SetComunitario& set = get_set(IdSet::DINERO);

    if (set.completo) {
        return 0;
    }

    RequisitoSet& requisito = set.requisitos.front();
    const std::uint32_t a_donar =
            std::min({cantidad, requisito.requerido - requisito.progreso, jugador.get_oro()});
    if (!jugador.gastar_oro(a_donar)) {
        return 0;
    }

    requisito.progreso += a_donar;
    revisar_completo(set);
    return a_donar;
}

void CentroComunitario::completar(IdSet id) {
    SetComunitario& set = get_set(id);
    for (RequisitoSet& requisito: set.requisitos) {
        requisito.progreso = requisito.requerido;
    }
    set.completo = true;
}

bool CentroComunitario::esta_completo(IdSet id) const { return get_set(id).completo; }

bool CentroComunitario::todos_completos() const {
    return std::all_of(sets.begin(), sets.end(),
                       [](const SetComunitario& set) { return set.completo; });
}

const std::string& CentroComunitario::get_nombre(IdSet id) const { return get_set(id).nombre; }

std::string CentroComunitario::describir(IdSet id) const {
    const SetComunitario& set = get_set(id);
    std::string texto = set.nombre + (set.completo ? SUFIJO_SET_COMPLETO : "") + ":";
    for (const RequisitoSet& requisito: set.requisitos) {
        texto += "\n- " + requisito.nombre + ": " + std::to_string(requisito.progreso) + "/" +
                 std::to_string(requisito.requerido);
    }
    return texto;
}

bool CentroComunitario::registrar_maximo(IdSet id, std::size_t indice_requisito,
                                         std::uint32_t valor) {
    SetComunitario& set = get_set(id);

    if (set.completo) {
        return false;
    }

    RequisitoSet& requisito = set.requisitos.at(indice_requisito);

    const std::uint32_t nuevo = std::min(requisito.requerido, valor);
    if (nuevo <= requisito.progreso) {
        return false;
    }

    requisito.progreso = nuevo;
    revisar_completo(set);
    return set.completo;
}

std::vector<DataSetComunitario> CentroComunitario::obtener_datos() const {
    std::vector<DataSetComunitario> datos;
    datos.reserve(sets.size());

    for (const SetComunitario& set: sets) {
        DataSetComunitario data_set;
        data_set.id = set.id;

        for (const RequisitoSet& req: set.requisitos) {
            data_set.progresos.push_back(req.progreso);
        }
        datos.push_back(std::move(data_set));
    }
    return datos;
}

void CentroComunitario::cargar_datos(const std::vector<DataSetComunitario>& datos) {
    for (const DataSetComunitario& data_set: datos) {
        SetComunitario& set = get_set(data_set.id);

        for (uint8_t i = 0; i < data_set.progresos.size() && i < set.requisitos.size(); ++i) {
            set.requisitos[i].progreso = data_set.progresos[i];
        }
        revisar_completo(set);
    }
}
