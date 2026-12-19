#ifndef ANIMACION_H
#define ANIMACION_H

// Lleva el tiempo de una animacion y calcula que frame toca mostrar
class Animacion {
private:
    float tiempo;  // segundos desde que empezo la animacion

public:
    Animacion();
    void reiniciar();
    void avanzar(float segundos);
    int frame(int cantidad_frames, float duracion_frame, bool repetir) const;
    bool termino(int cantidad_frames, float duracion_frame) const;
    float get_tiempo() const { return tiempo; }
};

#endif
