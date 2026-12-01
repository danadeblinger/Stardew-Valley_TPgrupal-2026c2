#include "tool_suelo.h"

#include <QGroupBox>
#include <QVBoxLayout>

#include "common/common_constantes.h"

ToolSuelo::ToolSuelo(QStackedWidget* pila_paneles, CacheImagenes& imagenes):
    ToolSuelo(pila_paneles, imagenes, Capa::SUELO)
{}

ToolSuelo::ToolSuelo(QStackedWidget* pila_paneles, CacheImagenes& imagenes, Capa capa):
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

    QGroupBox* info = new QGroupBox("Tile seleccionado", panel);
    layout->addWidget(info);
    QVBoxLayout* layout_info = new QVBoxLayout(info);
    this->etiqueta_id = new QLabel(info);
    this->etiqueta_colisiona = new QLabel(info);
    this->etiqueta_plantable = new QLabel(info);
    layout_info->addWidget(this->etiqueta_id);
    layout_info->addWidget(this->etiqueta_colisiona);
    layout_info->addWidget(this->etiqueta_plantable);
    
    elegir_tile(ID_SIN_TILE);
    this->conexion_paleta = QObject::connect(
            this->paleta, &QListWidget::currentItemChanged,
            [this](QListWidgetItem* actual, QListWidgetItem*) {
                elegir_tile(actual == nullptr ? ID_SIN_TILE
                                              : actual->data(Qt::UserRole).toUInt());
            });
}

ToolSuelo::~ToolSuelo() {
    QObject::disconnect(this->conexion_paleta);
}

void ToolSuelo::llenar_paleta() {
    const int lado = TAMANIO_TILE * ESCALA_ICONO;
    this->paleta->setIconSize(QSize(lado, lado));

    for (const uint32_t id: this->imagenes.ids_suelos()) {
        const QPixmap* imagen = this->imagenes.suelo(id);
        const QPixmap ampliada =
                imagen->scaled(lado, lado, Qt::IgnoreAspectRatio, Qt::FastTransformation);

        QListWidgetItem* item = new QListWidgetItem(QIcon(ampliada), QString(), this->paleta);
        item->setData(Qt::UserRole, id);
        item->setToolTip(QString::number(id));
    }
}

void ToolSuelo::elegir_tile(uint32_t id) {
    this->id_tile = id;

    const InfoTile* info = (id == ID_SIN_TILE) ? nullptr : this->imagenes.info_suelo(id);
    if (info == nullptr) {
        this->etiqueta_id->setText("Id: -");
        this->etiqueta_colisiona->setText("Colisiona: -");
        this->etiqueta_plantable->setText("Plantable: -");
        return;
    }
    this->etiqueta_id->setText("Id: " + QString::number(info->id));
    this->etiqueta_colisiona->setText(QString("Colisiona: ") + (info->colisiona ? "sí" : "no"));
    this->etiqueta_plantable->setText(QString("Plantable: ") + (info->plantable ? "sí" : "no"));
}

void ToolSuelo::accion_principal(int x, int y, Mapa& mapa) {
    if (this->id_tile == ID_SIN_TILE) {
        return;
    }
    mapa.tiles.at(static_cast<int>(this->capa)).at(y).at(x) = static_cast<int>(this->id_tile);
}

void ToolSuelo::accion_secundaria(int x, int y, Mapa& mapa) {
    mapa.tiles.at(static_cast<int>(this->capa)).at(y).at(x) = ID_SIN_TILE;
}
