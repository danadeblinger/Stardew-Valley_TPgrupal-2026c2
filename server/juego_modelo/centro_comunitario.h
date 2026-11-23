#ifndef CENTRO_COMUNITARIO_H
#define CENTRO_COMUNITARIO_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "server/persistencia/datos_persistencia.h"
#include "registro_objetos.h"

class Jugador;

struct RequisitoSet {
    std::string nombre;
    TipoObjeto objeto; 
    bool exige_calidad_alta; 
    std::uint32_t requerido;
    std::uint32_t progreso;
};

struct SetComunitario {
    IdSet id;
    std::string nombre;
    std::vector<RequisitoSet> requisitos;
    bool completo;
};

// Estado de los sets del centro comunitario de una partida (compartido por todos)
class CentroComunitario {
private:
    const RegistroObjetos& registro;
    std::vector<SetComunitario> sets;

    RequisitoSet crear_requisito(TipoObjeto objeto, bool exige_calidad_alta, std::uint32_t requerido) const;
    
    SetComunitario armar_set_cultivos() const;
    SetComunitario armar_set_metales() const;
    SetComunitario armar_set_animales() const;
    SetComunitario armar_set_pelea() const;
    SetComunitario armar_set_dinero() const;

    SetComunitario& get_set(IdSet id);
    const SetComunitario& get_set(IdSet id) const;
    
    RequisitoSet* buscar_requisito(SetComunitario& set, TipoObjeto objeto);
    bool calidad_sirve(const RequisitoSet& requisito, Calidad calidad) const;
    std::uint32_t donar_desde_inventario(Jugador& jugador, RequisitoSet& requisito, std::uint32_t cantidad);
    void revisar_completo(SetComunitario& set);

public:
    explicit CentroComunitario(const RegistroObjetos& registro);
   
    CentroComunitario(const CentroComunitario&) = delete;
    CentroComunitario& operator=(const CentroComunitario&) = delete;

    // Los dos devuelven cuantas unidades se donaron realmente (0 si no sirvio)
    std::uint32_t donar_objeto(Jugador& jugador, IdSet id, TipoObjeto objeto, std::uint32_t cantidad);
    std::uint32_t donar_monedas(Jugador& jugador, std::uint32_t cantidad);

    // Para el set de pelea, suma progreso al requisito
    void registrar_progreso(IdSet id, std::size_t indice_requisito, std::uint32_t cantidad);

    // Devuelve true si con este valor el set se completo recien
    bool registrar_maximo(IdSet id, std::size_t indice_requisito, std::uint32_t valor);

    void completar(IdSet id);
    bool esta_completo(IdSet id) const;
    bool todos_completos() const;

    const std::string& get_nombre(IdSet id) const;
    std::string describir(IdSet id) const;

    std::vector<DataSetComunitario> obtener_datos() const;
    void cargar_datos(const std::vector<DataSetComunitario>& datos);
    
};

#endif
