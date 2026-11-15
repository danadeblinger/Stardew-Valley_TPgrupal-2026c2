#include "pantalla.h"

Pantalla::Pantalla() = default;

Pantalla::~Pantalla() = default;

void Pantalla::actualizar_jugadores(const std::vector<JugadorDTO>&, std::uint32_t) {}

void Pantalla::actualizar_enemigos(const std::vector<EnemigoDTO>&) {}

void Pantalla::actualizar_proyectiles(const std::vector<ProyectilDTO>&) {}

void Pantalla::actualizar_dia(std::uint32_t) {}

void Pantalla::agregar_objeto(const ObjetoAgregadoMensaje&) {}

void Pantalla::actualizar_objeto(const ObjetoActualizadoMensaje&) {}

void Pantalla::eliminar_objeto(std::uint32_t) {}

void Pantalla::registrar_accion(const AccionRealizadaMensaje&) {}

void Pantalla::actualizar_inventario(const InventarioDTO&) {}

void Pantalla::seleccionar_slot(int) {}

void Pantalla::establecer_mapa(const MapaDatosDTO&) {}

void Pantalla::mostrar_fin_de_dia(const std::string&) {}

void Pantalla::procesar_evento(const SDL_Event&) {}

bool Pantalla::esta_en_fin_de_dia() const { return false; }

SDL2pp::Point Pantalla::get_camara() const { return SDL2pp::Point(0, 0); }

std::vector<AccionCliente> Pantalla::tomar_acciones() { return {}; }
