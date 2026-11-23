#ifndef NPC_H
#define NPC_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "server/juego_modelo/jugador.h"
#include "server/juego_modelo/mercado.h"
#include "server/juego_modelo/registro_objetos.h"
#include "server/juego_modelo/RNG.h"

#include "interactuable.h"

class Npc: public Interactuable {
private:
    const RegistroObjetos& registro;
    std::string nombre;
    std::string mensaje_bienvenida;
    RNG rng;
    std::vector<TipoObjeto> catalogo_completo;
    std::vector<TipoObjeto> catalogo_del_dia;
    std::vector<CategoriaObjeto> categorias_comprables;

    std::string armar_mensaje_catalogo(const Mercado& mercado) const;
    void decir(const Jugador& jugador, const std::string& texto,
        ResultadoAccionCliente& resultado, TipoChat tipo = TipoChat::NPC) const;
    uint32_t contar_en_inventario(const Jugador& jugador, TipoObjeto objeto) const;
    uint32_t precio_de_venta(TipoObjeto objeto, Calidad calidad, const Mercado& mercado) const;
    uint32_t retirar_y_cobrar(Jugador& jugador, TipoObjeto objeto, uint8_t cantidad, const Mercado& mercado) const;
    uint32_t precio_de_compra_con_mercado(uint32_t precio_base, const Mercado& mercado) const;
    uint32_t precio_de_compra(TipoObjeto objeto, const Mercado& mercado) const;

    const char* nombre_de_categoria(CategoriaObjeto categoria) const;
    std::string descripcion_categorias_comprables() const;
    void renovar_catalogo();

public:
    Npc(uint32_t id, TipoObjeto tipo_npc, const Hitbox& hitbox, const RegistroObjetos& registro,
        const std::string& nombre, const std::string& mensaje_bienvenida,
        const std::vector<TipoObjeto>& catalogo_completo,
        const std::vector<CategoriaObjeto>& categorias_comprables
    );
    const std::string& get_nombre() const;
    const std::string& get_mensaje_bienvenida() const;

    bool vende(TipoObjeto objeto) const;
    bool acepta_comprar(CategoriaObjeto categoria) const;

    void al_terminar_dia(ResultadoAccionCliente& resultado) override;
    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    virtual void consultar_catalogo(Jugador& jugador, const Mercado& mercado, ResultadoAccionCliente& resultado) override;
    virtual void comprar(Jugador& jugador, const std::string& item, uint8_t cantidad, 
        const Mercado& mercado, ResultadoAccionCliente& resultado) override;

    virtual void vender(Jugador& jugador, const std::string& item, uint8_t cantidad, 
        const Mercado& mercado, ResultadoAccionCliente& resultado) override;
};

#endif
