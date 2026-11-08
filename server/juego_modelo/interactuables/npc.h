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

public:
    Npc(uint32_t id, const Hitbox& hitbox, const RegistroObjetos& registro,
        const std::string& nombre, const std::string& mensaje_bienvenida,
        const std::vector<TipoObjeto>& catalogo_completo,
        const std::vector<CategoriaObjeto>& categorias_comprables);

    const std::string& get_nombre() const;
    const std::string& get_mensaje_bienvenida() const;
    const std::string& get_mensaje_catalogo() const;

    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void al_terminar_dia(ResultadoAccionCliente& resultado) override;
    void actualizar(float, MundoMapa&, ResultadoAccionCliente&) override { return; };
    bool debe_ser_eliminado() const override { return false; }

    bool vende(TipoObjeto objeto) const;
    bool acepta_comprar(CategoriaObjeto categoria) const;
};

#endif
