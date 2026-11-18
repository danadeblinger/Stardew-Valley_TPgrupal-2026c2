#ifndef NPC_H
#define NPC_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "server/juego_modelo/jugador.h"
#include "server/juego_modelo/registro_objetos.h"

#include "interactuable.h"

class Npc: public Interactuable {
private:
    const RegistroObjetos& registro;
    std::string nombre;
    std::string mensaje_bienvenida;

    std::vector<TipoObjeto> catalogo_completo;
    std::vector<TipoObjeto> catalogo_del_dia;
    std::string mensaje_catalogo;

    std::vector<CategoriaObjeto> categorias_comprables;

    void armar_mensaje_catalogo();
    void decir(const Jugador& jugador, const std::string& texto,
        ResultadoAccionCliente& resultado) const;
    uint32_t contar_en_inventario(const Jugador& jugador, TipoObjeto objeto) const;
    uint32_t precio_de_venta(TipoObjeto objeto, Calidad calidad) const;
    uint32_t retirar_y_cobrar(Jugador& jugador, TipoObjeto objeto, uint8_t cantidad) const;

public:
    Npc(uint32_t id, TipoObjeto tipo_npc, const Hitbox& hitbox, const RegistroObjetos& registro,
        const std::string& nombre, const std::string& mensaje_bienvenida,
        const std::vector<TipoObjeto>& catalogo_completo,
        const std::vector<CategoriaObjeto>& categorias_comprables
    );

    const std::string& get_nombre() const;
    const std::string& get_mensaje_bienvenida() const;
    const std::string& get_mensaje_catalogo() const;

    bool vende(TipoObjeto objeto) const;
    bool acepta_comprar(CategoriaObjeto categoria) const;

    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void consultar_catalogo(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void comprar(Jugador& jugador, const std::string& item, uint8_t cantidad,
        ResultadoAccionCliente& resultado) override;
    void vender(Jugador& jugador, const std::string& item, uint8_t cantidad,
        ResultadoAccionCliente& resultado) override;
};

#endif
