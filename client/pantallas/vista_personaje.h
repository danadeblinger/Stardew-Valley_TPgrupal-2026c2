#ifndef VISTA_PERSONAJE_H
#define VISTA_PERSONAJE_H

#include <QColor>
#include <QImage>
#include <QPainter>
#include <QPixmap>
#include <QRect>
#include <QString>
#include <QTimer>
#include <QWidget>
#include <algorithm>
#include <stdexcept>

#include "common/common_constantes.h"

// Vista previa animada del personaje: cuerpo + pelo sobre un fondo
class VistaPersonaje: public QWidget {
private:
    static constexpr int FRAMES_IDLE = 9;
    static constexpr int MS_POR_FRAME = 120;
    static constexpr int MARGEN = 3;

    QPixmap fondo;
    QImage cuerpo;
    QImage cuerpo_pintado;
    QImage pelo;
    QRect recorte;  // zona de cada frame donde esta dibujado el personaje
    int frame = 0;

    static QImage pintar(const QImage& original, const ColorRopa& ropa) {
        QImage imagen = original.copy();
        for (int y = 0; y < imagen.height(); ++y) {
            for (int x = 0; x < imagen.width(); ++x) {
                const QColor color = imagen.pixelColor(x, y);
                std::uint8_t r = color.red(), g = color.green(), b = color.blue();
                paleta_ropa::recolorear(r, g, b, ropa);
                imagen.setPixelColor(x, y, QColor(r, g, b, color.alpha()));
            }
        }
        return imagen;
    }

    static QImage cargar_tira(const QString& capa) {
        const QString ruta = QString(RUTA_JUGADOR) + "IDLE/" + capa + "_idle_strip9.png";
        const QImage imagen(ruta);
        if (imagen.isNull())
            throw std::runtime_error("No se pudo cargar la imagen: " + ruta.toStdString());
        return imagen.convertToFormat(QImage::Format_ARGB32);
    }

    static const char* nombre_capa(EstiloPelo estilo) {
        switch (estilo) {
            case EstiloPelo::BOWL:
                return PELO_BOWLHAIR;
            case EstiloPelo::CURLY:
                return PELO_CURLYHAIR;
            case EstiloPelo::LONG:
                return PELO_LONGHAIR;
            case EstiloPelo::MOP:
                return PELO_MOPHAIR;
            case EstiloPelo::SHORT:
                return PELO_SHORTHAIR;
            case EstiloPelo::SPIKEY:
                return PELO_SPIKEYHAIR;
        }
        return PELO_LONGHAIR;
    }

    // Los frames tienen mucho borde transparente: se busca el area ocupada
    QRect calcular_recorte() const {
        const int ancho = cuerpo.width() / FRAMES_IDLE;
        int izq = ancho, der = 0, arriba = cuerpo.height(), abajo = 0;
        for (int y = 0; y < cuerpo.height(); ++y) {
            for (int x = 0; x < cuerpo.width(); ++x) {
                if (qAlpha(cuerpo.pixel(x, y)) == 0)
                    continue;
                izq = std::min(izq, x % ancho);
                der = std::max(der, x % ancho);
                arriba = std::min(arriba, y);
                abajo = std::max(abajo, y);
            }
        }
        // margen extra para que entre el pelo
        return QRect(izq, arriba, der - izq + 1, abajo - arriba + 1)
                .adjusted(-MARGEN, -MARGEN * 2, MARGEN, MARGEN)
                .intersected(QRect(0, 0, ancho, cuerpo.height()));
    }

public:
    VistaPersonaje(const QString& ruta_fondo, EstiloPelo estilo,
                   const ColorRopa& ropa = ColorRopa{}, QWidget* parent = nullptr):
            QWidget(parent), fondo(ruta_fondo), cuerpo(cargar_tira(CAPA_CUERPO)) {
        cuerpo_pintado = (ropa.remera == 0 && ropa.pantalon == 0) ? cuerpo : pintar(cuerpo, ropa);
        recorte = calcular_recorte();
        cambiar_pelo(estilo);
        setFixedSize(150, 195);

        QTimer* reloj = new QTimer(this);
        QObject::connect(reloj, &QTimer::timeout, this, [this]() {
            frame = (frame + 1) % FRAMES_IDLE;
            update();
        });
        reloj->start(MS_POR_FRAME);
    }

    void cambiar_pelo(EstiloPelo estilo) {
        pelo = cargar_tira(nombre_capa(estilo));
        update();
    }

    void cambiar_ropa(const ColorRopa& ropa) {
        cuerpo_pintado = pintar(cuerpo, ropa);
        update();
    }

    static QString nombre_visible(EstiloPelo estilo) {
        switch (estilo) {
            case EstiloPelo::BOWL:
                return QString::fromUtf8("Taza");
            case EstiloPelo::CURLY:
                return QString::fromUtf8("Rulos");
            case EstiloPelo::LONG:
                return QString::fromUtf8("Largo");
            case EstiloPelo::MOP:
                return QString::fromUtf8("Despeinado");
            case EstiloPelo::SHORT:
                return QString::fromUtf8("Corto");
            case EstiloPelo::SPIKEY:
                return QString::fromUtf8("Puntas");
        }
        return QString();
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter pintor(this);
        if (!fondo.isNull())
            pintor.drawPixmap(rect(), fondo);

        // escala entera para que el pixel art no se deforme
        const int escala = std::max(
                1, std::min(width() / recorte.width(), height() / recorte.height()));
        const QRect destino((width() - recorte.width() * escala) / 2,
                            height() - recorte.height() * escala - height() / 12,
                            recorte.width() * escala, recorte.height() * escala);
        const QRect origen =
                recorte.translated(frame * (cuerpo.width() / FRAMES_IDLE), 0);
        pintor.drawImage(destino, cuerpo_pintado, origen);
        pintor.drawImage(destino, pelo, origen);
    }
};

#endif
