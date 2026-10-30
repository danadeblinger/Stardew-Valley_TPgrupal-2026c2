#ifndef COMANDO_H
#define COMANDO_H

#include <memory>

class Juego;

// me baso en el patron Command
class Comando {
public:
    virtual ~Comando() = default;
    virtual void ejecutar(Juego& juego) = 0;
};

using ComandoPtr = std::shared_ptr<Comando>;

#endif
