#ifndef COMANDOS_JUEGO_H
#define COMANDOS_JUEGO_H

#include <cstdint>
#include <string>

#include "common/common_direccion.h"
#include "common/common_mensajes.h"

#include "comando.h"

// comandos que los hilos de la red le dejan al game loop

class ComandoCrearJugador: public Comando {
private:
    const uint32_t id_jugador;
    const std::string nombre_personaje;
    const EstiloPelo estilo_pelo;
    const ColorRopa ropa;

public:
    ComandoCrearJugador(uint32_t id_jugador, const std::string& nombre_personaje,
                        EstiloPelo estilo_pelo, const ColorRopa& ropa = ColorRopa{});
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoRemoverJugador: public Comando {
private:
    const uint32_t id_jugador;

public:
    explicit ComandoRemoverJugador(uint32_t id_jugador);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoIniciarMovimiento: public Comando {
private:
    const uint32_t id_jugador;
    const Direccion direccion;

public:
    ComandoIniciarMovimiento(uint32_t id_jugador, Direccion direccion);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoDetenerMovimiento: public Comando {
private:
    const uint32_t id_jugador;

public:
    explicit ComandoDetenerMovimiento(uint32_t id_jugador);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoChatPublico: public Comando {
private:
    const uint32_t id_jugador;
    const std::string texto;

public:
    ComandoChatPublico(uint32_t id_jugador, const std::string& texto);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoChatPrivado: public Comando {
private:
    const uint32_t id_jugador;
    const std::string destinatario;
    const std::string texto;

public:
    ComandoChatPrivado(uint32_t id_jugador, const std::string& destinatario,
                       const std::string& texto);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoOfrecerRegalo: public Comando {
private:
    const uint32_t id_jugador;
    const uint32_t id_destinatario;
    const uint8_t casillero;
    const uint8_t cantidad;

public:
    ComandoOfrecerRegalo(uint32_t id_jugador, uint32_t id_destinatario, uint8_t casillero,
                         uint8_t cantidad);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoResponderRegalo: public Comando {
private:
    const uint32_t id_jugador;
    const uint32_t id_emisor_del_regalo;
    const bool es_aceptado;

public:
    ComandoResponderRegalo(uint32_t id_jugador, uint32_t id_emisor, bool es_aceptado);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoInteractuar: public Comando {
private:
    const uint32_t id_jugador;
    const uint16_t x_tile;
    const uint16_t y_tile;

public:
    ComandoInteractuar(uint32_t id_jugador, uint16_t x_tile, uint16_t y_tile);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoDepositarEnCofre: public Comando {
private:
    const uint32_t id_jugador;
    const uint32_t id_cofre;
    const uint8_t casillero;
    const uint8_t cantidad;

public:
    ComandoDepositarEnCofre(uint32_t id_jugador, uint32_t id_cofre, uint8_t casillero,
                            uint8_t cantidad);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoRetirarDeCofre: public Comando {
private:
    const uint32_t id_jugador;
    const uint32_t id_cofre;
    const uint8_t casillero;
    const uint8_t cantidad;

public:
    ComandoRetirarDeCofre(uint32_t id_jugador, uint32_t id_cofre, uint8_t casillero,
                          uint8_t cantidad);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoUsarObjeto: public Comando {
private:
    const uint32_t id_jugador;
    const uint8_t casillero;
    const uint16_t x_tile;
    const uint16_t y_tile;

public:
    ComandoUsarObjeto(uint32_t id_jugador, uint8_t casillero, uint16_t x_tile, uint16_t y_tile);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoIniciarDefensa: public Comando {
private:
    const uint32_t id_jugador;
    const uint8_t casillero;

public:
    ComandoIniciarDefensa(uint32_t id_jugador, uint8_t casillero);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoDetenerDefensa: public Comando {
private:
    const uint32_t id_jugador;

public:
    explicit ComandoDetenerDefensa(uint32_t id_jugador);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoConfirmarFinDia: public Comando {
private:
    const uint32_t id_jugador;

public:
    explicit ComandoConfirmarFinDia(uint32_t id_jugador);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoConsultarCatalogo: public Comando {
private:
    const uint32_t id_jugador;

public:
    explicit ComandoConsultarCatalogo(uint32_t id_jugador);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoComprar: public Comando {
private:
    const uint32_t id_jugador;
    const std::string item;
    const uint8_t cantidad;

public:
    ComandoComprar(uint32_t id_jugador, const std::string& item, uint8_t cantidad);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoVender: public Comando {
private:
    const uint32_t id_jugador;
    const std::string item;
    const uint8_t cantidad;

public:
    ComandoVender(uint32_t id_jugador, const std::string& item, uint8_t cantidad);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoCheat: public Comando {
private:
    const uint32_t id_jugador;
    const CheatMensaje cheat;

public:
    ComandoCheat(uint32_t id_jugador, const CheatMensaje& cheat);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoAgregarASet: public Comando {
private:
    const uint32_t id_jugador;
    const std::string item;
    const uint16_t cantidad;

public:
    ComandoAgregarASet(uint32_t id_jugador, const std::string& item, uint16_t cantidad);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoConsultarSet: public Comando {
private:
    const uint32_t id_jugador;

public:
    explicit ComandoConsultarSet(uint32_t id_jugador);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

class ComandoDormir: public Comando {
private:
    const uint32_t id_jugador;

public:
    explicit ComandoDormir(uint32_t id_jugador);
    ResultadoAccionCliente ejecutar(Juego& juego) override;
};

#endif
