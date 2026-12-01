#include "tool_decoracion_ambiente.h"

#include <algorithm>

#include <QGroupBox>
#include <QVBoxLayout>

#include "common/common_constantes.h"

ToolDecoracionAmbiente::ToolDecoracionAmbiente(QStackedWidget* pila_paneles,
                                               CacheImagenes& imagenes):
    ToolDecoracionAmbiente(pila_paneles, imagenes, Capa::DECORACION_AMBIENTE)
{}

ToolDecoracionAmbiente::ToolDecoracionAmbiente(QStackedWidget* pila_paneles,
                                               CacheImagenes& imagenes, Capa capa):
    Tool(pila_paneles),
    imagenes(imagenes),
    capa(capa)
{
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    QVBoxLayout* layout = new QVBoxLayout(panel);

    this->paleta = new QListWidget(panel);
    layout->addWidget(this->paleta, 1);
    this->paleta->setViewMode(QListView::IconMode);
    this->paleta->setResizeMode(QListView::Adjust);
    this->paleta->setMovement(QListView::Static);
    this->paleta->setUniformItemSizes(true);
    this->paleta->setSelectionMode(QAbstractItemView::SingleSelection);
    this->paleta->setSpacing(4);
    llenar_paleta();

    QGroupBox* info = new QGroupBox("Decoración seleccionada", panel);
    layout->addWidget(info);
    QVBoxLayout* layout_info = new QVBoxLayout(info);
    this->etiqueta_id = new QLabel(info);
    this->etiqueta_nombre = new QLabel(info);
    this->etiqueta_tamanio = new QLabel(info);
    this->etiqueta_colisiona = new QLabel(info);
    layout_info->addWidget(this->etiqueta_id);
    layout_info->addWidget(this->etiqueta_nombre);
    layout_info->addWidget(this->etiqueta_tamanio);
    layout_info->addWidget(this->etiqueta_colisiona);

    elegir_decoracion(ID_SIN_TILE);
    this->conexion_paleta = QObject::connect(
            this->paleta, &QListWidget::currentItemChanged,
            [this](QListWidgetItem* actual, QListWidgetItem*) {
                elegir_decoracion(actual == nullptr ? ID_SIN_TILE
                                                    : actual->data(Qt::UserRole).toUInt());
            });
}

ToolDecoracionAmbiente::~ToolDecoracionAmbiente() {
    QObject::disconnect(this->conexion_paleta);
}

void ToolDecoracionAmbiente::llenar_paleta() {
    this->paleta->setIconSize(QSize(LADO_ICONO, LADO_ICONO));

    for (const uint32_t id: this->imagenes.ids_decoraciones()) {
        const QPixmap* imagen = this->imagenes.decoracion(id);
        if (imagen == nullptr) {
            continue;
        }
        // Se entra en el cuadrado del icono sin deformar la decoracion
        const QPixmap reducida = imagen->scaled(LADO_ICONO, LADO_ICONO, Qt::KeepAspectRatio,
                                                Qt::FastTransformation);

        QListWidgetItem* item = new QListWidgetItem(QIcon(reducida), QString(), this->paleta);
        item->setData(Qt::UserRole, id);

        const InfoTile* info = this->imagenes.info_decoracion(id);
        QString ayuda = QString::number(id);
        if (info != nullptr && !info->nombre.empty()) {
            ayuda += " - " + QString::fromStdString(info->nombre);
        }
        item->setToolTip(ayuda);
    }
}

void ToolDecoracionAmbiente::elegir_decoracion(uint32_t id) {
    this->id_decoracion = id;

    const InfoTile* info = (id == ID_SIN_TILE) ? nullptr : this->imagenes.info_decoracion(id);
    if (info == nullptr) {
        this->etiqueta_id->setText("Id: -");
        this->etiqueta_nombre->setText("Nombre: -");
        this->etiqueta_tamanio->setText("Tamaño (tiles): -");
        this->etiqueta_colisiona->setText("Colisiona: -");
        return;
    }
    this->etiqueta_id->setText("Id: " + QString::number(info->id));
    this->etiqueta_nombre->setText("Nombre: " + QString::fromStdString(info->nombre));
    this->etiqueta_tamanio->setText("Tamaño (tiles): " + QString::number(info->ancho_tile) +
                                    " x " + QString::number(info->alto_tile));
    this->etiqueta_colisiona->setText(QString("Colisiona: ") + (info->colisiona ? "sí" : "no"));
}

bool ToolDecoracionAmbiente::cubre(const InfoTile* info, int ancla_x, int ancla_y, int x, int y) {
    // Si el id no esta en el catalogo se dibuja como un tile solo, sin desplazamiento
    const int ancho = (info == nullptr) ? 1 : info->ancho_tile;
    const int alto = (info == nullptr) ? 1 : info->alto_tile;
    const int izquierda = ancla_x + ((info == nullptr) ? 0 : info->offset_x);
    const int arriba = ancla_y + ((info == nullptr) ? 0 : info->offset_y);
    return izquierda <= x && x < izquierda + ancho && arriba <= y && y < arriba + alto;
}

std::optional<QPoint> ToolDecoracionAmbiente::buscar_ancla(const Mapa& mapa, int x, int y) const {
    const matriz& ids = mapa.tiles.at(static_cast<int>(this->capa));

    const int fila_min = std::max(0, y - MARGEN_BUSQUEDA);
    const int fila_max = std::min(mapa.alto - 1, y + MARGEN_BUSQUEDA);
    const int columna_min = std::max(0, x - MARGEN_BUSQUEDA);
    const int columna_max = std::min(mapa.ancho - 1, x + MARGEN_BUSQUEDA);

    // Se dibujan por filas y columnas crecientes, asi que la que se ve arriba es la ultima
    for (int fila = fila_max; fila >= fila_min; --fila) {
        for (int columna = columna_max; columna >= columna_min; --columna) {
            const uint32_t id = static_cast<uint32_t>(ids.at(fila).at(columna));
            if (id == ID_SIN_TILE) {
                continue;
            }
            if (cubre(this->imagenes.info_decoracion(id), columna, fila, x, y)) {
                return QPoint(columna, fila);
            }
        }
    }
    return std::nullopt;
}

void ToolDecoracionAmbiente::accion_principal(int x, int y, Mapa& mapa) {
    if (this->id_decoracion == ID_SIN_TILE) {
        return;
    }
    mapa.tiles.at(static_cast<int>(this->capa)).at(y).at(x) =
            static_cast<int>(this->id_decoracion);
}

void ToolDecoracionAmbiente::accion_secundaria(int x, int y, Mapa& mapa) {
    const std::optional<QPoint> ancla = buscar_ancla(mapa, x, y);
    if (!ancla.has_value()) {
        return;
    }
    mapa.tiles.at(static_cast<int>(this->capa)).at(ancla->y()).at(ancla->x()) = ID_SIN_TILE;
}
