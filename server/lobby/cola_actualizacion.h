#ifndef COLA_ACTUALIZACION_H
#define COLA_ACTUALIZACION_H

#include <memory>

#include "common/common_queue.h"

#include "common/common_mensajes.h"

// cola de cada cliente
using ColaActualizacion = Queue<MensajeServidor>;
// ver si la mejor referencia para usar es shared_ptr
using ColaActualizacionPtr = std::shared_ptr<ColaActualizacion>;

#endif
