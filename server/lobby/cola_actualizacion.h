#ifndef COLA_ACTUALIZACION_H
#define COLA_ACTUALIZACION_H

#include <memory>

#include "common/common_mensajes.h"
#include "common/common_queue.h"

// cola de cada cliente
using ColaActualizacion = Queue<MensajeServidor>;
using ColaActualizacionPtr = std::shared_ptr<ColaActualizacion>;

#endif
