#include "pantalla_qt.h"

#include <stdexcept>
#include <utility>

#include <QSize>
#include <QIcon>
#include <QPalette>
#include <QPixmap>
#include <QPushButton>
#include <QString>
#include <QWidget>

QPixmap PantallaQT::cargar_imagen(const QString& nombre) const {
    QPixmap pixmap(nombre);
    if (pixmap.isNull())
        throw std::runtime_error("No se pudo cargar la imagen: " + nombre.toStdString());
    return pixmap;
}

void PantallaQT::aplicar_fondo() {
    const QSize tamanio = this->ventana.size();
    if (tamanio == this->tamanio_ventana)
        return;
    this->tamanio_ventana = tamanio;

    QPixmap fondo = this->imagen_fondo_original.scaled(
        tamanio, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    fondo = fondo.copy(
        (fondo.width() - tamanio.width()) / 2,
        (fondo.height() - tamanio.height()) / 2,
        tamanio.width(), tamanio.height());

    QPalette paleta;
    paleta.setBrush(QPalette::Window, fondo);
    this->ventana.setPalette(paleta);
    this->ventana.setAutoFillBackground(true);
}
