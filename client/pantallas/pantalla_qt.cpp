#include "pantalla_qt.h"
#include <QFile>
#include <QIODevice>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QPalette>
#include <QPixmap>
#include <QSize>
#include <QString>
#include <QWidget>
#include <functional>
#include <stdexcept>
#include <utility>

PantallaQT::PantallaQT(): imagen_fondo_original(QString(RutasLobby::RUTA_FONDO)) {
    this->ventana.setWindowTitle(this->NOMBRE_VENTANA);
    this->ventana.resize(this->ANCHO_VENTANA, this->ALTO_VENTANA);
    this->aplicar_fondo();
    QFontDatabase::addApplicationFont(QString(RutasLobby::RUTA_FUENTE));
    this->aplicar_estilo(); }

QVBoxLayout* PantallaQT::crear_contenedor_principal() {
    QHBoxLayout* layout_ventana = new QHBoxLayout(&(this->ventana));
    layout_ventana->setContentsMargins(30, 30, 30, 30);
    layout_ventana->addStretch(1);
    QLabel* contenedor_principal = new QLabel();
    layout_ventana->addWidget(contenedor_principal, 5);
    contenedor_principal->setObjectName("contenedor_principal");
    layout_ventana->addStretch(1);
    QVBoxLayout* layout_principal = new QVBoxLayout(contenedor_principal);
    layout_principal->setContentsMargins(20, 20, 20, 20);
    layout_principal->setSpacing(15);
    return layout_principal; }

QLineEdit* PantallaQT::apartado_nombre_e_imagen_personje(QVBoxLayout* layout_principal, int peso) {
    (void)peso;
    // Izquierda: vista previa. Derecha: nombre y selectores (los agrega el otro apartado)
    QHBoxLayout* primer_apartado = new QHBoxLayout;
    layout_principal->addLayout(primer_apartado);
    primer_apartado->setSpacing(20);
    this->vista_personaje =
            new VistaPersonaje(RutasLobby::RUTA_PERSONAJE_FONDO, this->estilo_elegido);
    primer_apartado->addWidget(this->vista_personaje, 0, Qt::AlignTop);
    this->columna_personalizacion = new QVBoxLayout;
    this->columna_personalizacion->setSpacing(8);
    primer_apartado->addLayout(this->columna_personalizacion, 1);
    this->columna_personalizacion->addWidget(new QLabel("Nombre: "));
    QLineEdit* campo_nombre = new QLineEdit;
    this->columna_personalizacion->addWidget(campo_nombre);
    return campo_nombre; }

void PantallaQT::apartado_personalizacion_de_personaje(QVBoxLayout* layout_principal, int peso) {
    (void)layout_principal;
    (void)peso;
    QVBoxLayout* segundo_apartado = this->columna_personalizacion;
    // Una fila "Etiqueta  < nombre >" por cada cosa que se puede personalizar
    const auto agregar_selector = [this, segundo_apartado](
                                          const QString& titulo, const QString& inicial,
                                          std::function<QString(int)> mover) {
        QHBoxLayout* fila = new QHBoxLayout;
        segundo_apartado->addLayout(fila);
        QLabel* etiqueta = new QLabel(titulo);
        etiqueta->setMinimumWidth(85);
        QPushButton* anterior = new QPushButton(QString::fromUtf8("◀"));
        QLabel* nombre = new QLabel(inicial);
        nombre->setObjectName("nombre_opcion");
        nombre->setAlignment(Qt::AlignCenter);
        QPushButton* posterior = new QPushButton(QString::fromUtf8("▶"));
        fila->addWidget(etiqueta);
        fila->addWidget(anterior);
        fila->addWidget(nombre, 1);
        fila->addWidget(posterior);
        QObject::connect(anterior, &QPushButton::clicked, &(this->ventana),
                         [nombre, mover]() { nombre->setText(mover(-1)); });
        QObject::connect(posterior, &QPushButton::clicked, &(this->ventana),
                         [nombre, mover]() { nombre->setText(mover(1)); });
    };

    const auto rotar = [](int actual, int paso, int cantidad) {
        return (actual + paso + cantidad) % cantidad;
    };

    agregar_selector(
            "Peinado:", VistaPersonaje::nombre_visible(this->estilo_elegido),
            [this, rotar](int paso) {
                this->estilo_elegido = static_cast<EstiloPelo>(rotar(
                        static_cast<int>(this->estilo_elegido), paso, CANTIDAD_ESTILOS_PELO));
                this->vista_personaje->cambiar_pelo(this->estilo_elegido);
                return VistaPersonaje::nombre_visible(this->estilo_elegido);
            });
    agregar_selector(
            "Remera:", QString::fromUtf8(paleta_ropa::NOMBRES_REMERA[0]),
            [this, rotar](int paso) {
                this->ropa_elegida.remera = static_cast<std::uint8_t>(
                        rotar(this->ropa_elegida.remera, paso, CANTIDAD_COLORES_ROPA));
                this->vista_personaje->cambiar_ropa(this->ropa_elegida);
                return QString::fromUtf8(
                        paleta_ropa::NOMBRES_REMERA[this->ropa_elegida.remera]);
            });
    agregar_selector(
            QString::fromUtf8("Pantalón:"),
            QString::fromUtf8(paleta_ropa::NOMBRES_PANTALON[0]), [this, rotar](int paso) {
                this->ropa_elegida.pantalon = static_cast<std::uint8_t>(
                        rotar(this->ropa_elegida.pantalon, paso, CANTIDAD_COLORES_ROPA));
                this->vista_personaje->cambiar_ropa(this->ropa_elegida);
                return QString::fromUtf8(
                        paleta_ropa::NOMBRES_PANTALON[this->ropa_elegida.pantalon]);
            });
    segundo_apartado->addStretch(); }

QLineEdit* PantallaQT::apartado_personalizacion_de_granja(QVBoxLayout* layout_principal, int peso) {
    QHBoxLayout* tercer_apartado = new QHBoxLayout;
    layout_principal->addLayout(tercer_apartado, peso);
    QVBoxLayout* layout_granja = new QVBoxLayout;
    tercer_apartado->addLayout(layout_granja);
    QLabel* leyenda_granja = new QLabel("Nombre de la granja:");
    layout_granja->addWidget(leyenda_granja);
    QLineEdit* campo_granja = new QLineEdit;
    layout_granja->addWidget(campo_granja);
    layout_granja->addStretch();
    return campo_granja; }

QPixmap PantallaQT::cargar_imagen(const QString& nombre) const {
    QPixmap pixmap(nombre);
    if (pixmap.isNull())
    throw std::runtime_error("No se pudo cargar la imagen: " + nombre.toStdString());
    return pixmap; }

void PantallaQT::aplicar_fondo() {
    const QSize tamanio = this->ventana.size();
    if (tamanio == this->tamanio_ventana)
    return;
    this->tamanio_ventana = tamanio;
    QPixmap fondo = this->imagen_fondo_original.scaled(tamanio, Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation);
    fondo = fondo.copy((fondo.width() - tamanio.width()) / 2,
            (fondo.height() - tamanio.height()) / 2, tamanio.width(), tamanio.height());
    QPalette paleta;
    paleta.setBrush(QPalette::Window, fondo);
    this->ventana.setPalette(paleta);
    this->ventana.setAutoFillBackground(true); }

void PantallaQT::aplicar_estilo() {
    const QString ruta = RutasLobby::RUTA_ESTILO;
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
    throw std::runtime_error("No se pudo abrir el estilo: " + ruta.toStdString());
    const QString extra =
    "QLabel#nombre_opcion { background: #f6d99b; color: #4a2a12; border: 3px solid #8a4b20;"
    " border-radius: 6px; padding: 3px; font-size: 16px; }"
    "QLineEdit { background: #fff3d6; color: #4a2a12; border: 3px solid #8a4b20;"
    " border-radius: 6px; padding: 6px; }"
    "QFrame#tarjeta_partida { background: #fff3d6; border: 3px solid #8a4b20;"
    " border-radius: 8px; }"
    "QFrame#tarjeta_partida QLabel { background: transparent; color: #4a2a12; }"
    "QLabel#titulo_partida { font-size: 20px; font-weight: bold; }"
    "QLabel#aviso_vacio { background: transparent; color: #4a2a12; font-size: 16px; }";
    this->ventana.setStyleSheet(QString::fromUtf8(archivo.readAll()) + extra); }
