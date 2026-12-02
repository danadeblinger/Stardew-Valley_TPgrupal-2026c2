#ifndef QLABEL_CON_RATIO_H
#define QLABEL_CON_RATIO_H

#include <QLabel>
#include <QResizeEvent>
#include <QSize>

class QLabelConRatio: public QLabel {
    // Q_OBJECT
private:
    QSize ratio;

    static QSize validar(const QSize& ratio) {
        if (ratio.width() <= 0 || ratio.height() <= 0)
            return QSize(1, 1);
        return ratio;
    }

    void ajustar_ancho() {
        const int ancho = this->height() * this->ratio.width() / this->ratio.height();
        if (ancho != this->width())
            this->setFixedWidth(ancho);
    }

public:
    explicit QLabelConRatio(const QSize& ratio = QSize(1, 1), QWidget* parent = nullptr):
            QLabel(parent), ratio(validar(ratio)) {}

    void establecer_ratio(const QSize& nuevo_ratio) {
        this->ratio = validar(nuevo_ratio);
        this->ajustar_ancho();
    }

protected:
    void resizeEvent(QResizeEvent* evento) override {
        QLabel::resizeEvent(evento);
        this->ajustar_ancho();
    }
};

#endif
