#include "tool_elementos.h"

#include <QFormLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <algorithm>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace {
constexpr int LADO_MAXIMO_ELEMENTO = 50;

// Crea el panel (titulo + formulario) y devuelve el formulario para agregarle filas.
QFormLayout* armar_panel(QWidget* panel, const QString& titulo, const QString& ayuda) {
    QVBoxLayout* layout = new QVBoxLayout(panel);
    QLabel* etiqueta_titulo = new QLabel("<b>" + titulo + "</b>", panel);
    layout->addWidget(etiqueta_titulo);
    QLabel* etiqueta_ayuda = new QLabel(ayuda, panel);
    etiqueta_ayuda->setWordWrap(true);
    layout->addWidget(etiqueta_ayuda);
    QFormLayout* formulario = new QFormLayout();
    layout->addLayout(formulario);
    layout->addStretch(1);
    return formulario;
}

QComboBox* armar_combo(QWidget* padre, std::span<const char* const> opciones) {
    QComboBox* combo = new QComboBox(padre);
    for (const char* opcion: opciones) {
        combo->addItem(opcion);
    }
    return combo;
}

QSpinBox* armar_spin(QWidget* padre, int minimo, int maximo, int valor) {
    QSpinBox* spin = new QSpinBox(padre);
    spin->setRange(minimo, maximo);
    spin->setValue(valor);
    return spin;
}

bool contiene(int x, int y, int ancho, int alto, int px, int py) {
    return x <= px && px < x + ancho && y <= py && py < y + alto;
}

template <typename Elemento>
void quitar_en_tile(std::vector<Elemento>& elementos, int x, int y) {
    std::erase_if(elementos, [&](const Elemento& e) { return e.x == x && e.y == y; });
}

template <typename Elemento>
void quitar_rect_en_tile(std::vector<Elemento>& elementos, int x, int y) {
    std::erase_if(elementos,
                  [&](const Elemento& e) { return contiene(e.x, e.y, e.ancho, e.alto, x, y); });
}

// Evita que un elemento de varios tiles se salga del mapa
int ajustar_lado(int lado, int origen, int limite_mapa) {
    return std::max(1, std::min(lado, limite_mapa - origen));
}
}  // namespace

// ====== APARICION ======

ToolAparicion::ToolAparicion(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    armar_panel(panel, "Punto de aparición",
                "Clic izquierdo: poner. Clic derecho: sacar.\nDonde aparecen los jugadores.");
}

void ToolAparicion::accion_principal(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.apariciones, x, y);
    mapa.apariciones.push_back(Aparicion{x, y});
}

void ToolAparicion::accion_secundaria(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.apariciones, x, y);
}

// ====== PORTAL ======

ToolPortal::ToolPortal(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    QFormLayout* form =
            armar_panel(panel, "Portal",
                        "Clic izquierdo: poner (el clic es la esquina superior izquierda). "
                        "Clic derecho: sacar.");

    this->destino = new QLineEdit(panel);
    this->destino->setPlaceholderText("nombre del mapa destino");
    this->destino_x = armar_spin(panel, 0, 9999, 0);
    this->destino_y = armar_spin(panel, 0, 9999, 0);
    this->ancho = armar_spin(panel, 1, LADO_MAXIMO_ELEMENTO, 1);
    this->alto = armar_spin(panel, 1, LADO_MAXIMO_ELEMENTO, 1);
    this->escalera = new QCheckBox("Es escalera", panel);

    form->addRow("Mapa destino:", this->destino);
    form->addRow("Destino X:", this->destino_x);
    form->addRow("Destino Y:", this->destino_y);
    form->addRow("Ancho (tiles):", this->ancho);
    form->addRow("Alto (tiles):", this->alto);
    form->addRow(this->escalera);
}

void ToolPortal::accion_principal(int x, int y, Mapa& mapa) {
    const std::string nombre = this->destino->text().trimmed().toStdString();
    if (nombre.empty()) {
        return;  // un portal sin destino no es valido, no se pone
    }
    Portal p;
    p.x = x;
    p.y = y;
    p.ancho = ajustar_lado(this->ancho->value(), x, mapa.ancho);
    p.alto = ajustar_lado(this->alto->value(), y, mapa.alto);
    p.destino = nombre;
    p.destino_x = this->destino_x->value();
    p.destino_y = this->destino_y->value();
    p.escalera = this->escalera->isChecked();

    quitar_en_tile(mapa.portales, x, y);
    mapa.portales.push_back(p);
}

void ToolPortal::accion_secundaria(int x, int y, Mapa& mapa) {
    quitar_rect_en_tile(mapa.portales, x, y);
}

// ====== ENEMIGO ======

ToolEnemigo::ToolEnemigo(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    QFormLayout* form =
            armar_panel(panel, "Enemigo",
                        "Clic izquierdo: poner. Clic derecho: sacar (también sobre la pareja del "
                        "vampiro).");

    this->tipo = armar_combo(panel, TIPOS_ENEMIGO);
    this->llama = armar_combo(panel, TIPOS_LLAMA);
    this->pareja_dx = armar_spin(panel, -LADO_MAXIMO_ELEMENTO, LADO_MAXIMO_ELEMENTO, 3);
    this->pareja_dy = armar_spin(panel, -LADO_MAXIMO_ELEMENTO, LADO_MAXIMO_ELEMENTO, 0);

    form->addRow("Tipo:", this->tipo);
    form->addRow("Llama:", this->llama);
    form->addRow("Pareja dX (vampiro):", this->pareja_dx);
    form->addRow("Pareja dY (vampiro):", this->pareja_dy);

    const auto actualizar_pareja = [this](const QString& tipo_elegido) {
        const bool es_vampiro = tipo_elegido == "vampiro";
        this->pareja_dx->setEnabled(es_vampiro);
        this->pareja_dy->setEnabled(es_vampiro);
    };
    QObject::connect(this->tipo, &QComboBox::currentTextChanged, panel, actualizar_pareja);
    actualizar_pareja(this->tipo->currentText());
}

void ToolEnemigo::accion_principal(int x, int y, Mapa& mapa) {
    Enemigo e;
    e.tipo = this->tipo->currentText().toStdString();
    e.llama = this->llama->currentText().toStdString();
    e.x = x;
    e.y = y;
    if (e.tipo == "vampiro") {
        int px = x + this->pareja_dx->value();
        int py = y + this->pareja_dy->value();
        if (px < 0 || px >= mapa.ancho) {
            px = x - this->pareja_dx->value();
        }
        if (py < 0 || py >= mapa.alto) {
            py = y - this->pareja_dy->value();
        }
        px = std::clamp(px, 0, mapa.ancho - 1);
        py = std::clamp(py, 0, mapa.alto - 1);
        e.pareja = std::make_pair(px, py);
    }
    quitar_en_tile(mapa.enemigos, x, y);
    mapa.enemigos.push_back(e);
}

void ToolEnemigo::accion_secundaria(int x, int y, Mapa& mapa) {
    std::erase_if(mapa.enemigos, [&](const Enemigo& e) {
        const bool es_pareja =
                e.pareja.has_value() && e.pareja->first == x && e.pareja->second == y;
        return (e.x == x && e.y == y) || es_pareja;
    });
}

// ====== TRAMPA ======

ToolTrampa::ToolTrampa(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    QFormLayout* form = armar_panel(panel, "Trampa", "Clic izquierdo: poner. Clic derecho: sacar.");
    this->tipo = armar_combo(panel, TIPOS_TRAMPA);
    form->addRow("Tipo:", this->tipo);
}

void ToolTrampa::accion_principal(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.trampas, x, y);
    mapa.trampas.push_back(Trampa{this->tipo->currentText().toStdString(), x, y});
}

void ToolTrampa::accion_secundaria(int x, int y, Mapa& mapa) { quitar_en_tile(mapa.trampas, x, y); }

// ====== COFRE DE ORO ======

ToolCofreOro::ToolCofreOro(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    armar_panel(panel, "Cofre de oro", "Clic izquierdo: poner. Clic derecho: sacar.");
}

void ToolCofreOro::accion_principal(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.cofres_oro, x, y);
    mapa.cofres_oro.push_back(CofreOro{x, y});
}

void ToolCofreOro::accion_secundaria(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.cofres_oro, x, y);
}

// ====== MINERAL ======

ToolMineral::ToolMineral(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    QFormLayout* form =
            armar_panel(panel, "Mineral", "Clic izquierdo: poner. Clic derecho: sacar.");
    this->tipo = armar_combo(panel, TIPOS_MINERAL);
    form->addRow("Tipo:", this->tipo);
}

void ToolMineral::accion_principal(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.minerales, x, y);
    mapa.minerales.push_back(Mineral{this->tipo->currentText().toStdString(), x, y});
}

void ToolMineral::accion_secundaria(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.minerales, x, y);
}

// ====== NPC ======

ToolNPC::ToolNPC(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    QFormLayout* form = armar_panel(panel, "NPC", "Clic izquierdo: poner. Clic derecho: sacar.");
    this->tipo = armar_combo(panel, TIPOS_NPC);
    form->addRow("Tipo:", this->tipo);
}

void ToolNPC::accion_principal(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.npcs, x, y);
    mapa.npcs.push_back(NPC{this->tipo->currentText().toStdString(), x, y});
}

void ToolNPC::accion_secundaria(int x, int y, Mapa& mapa) { quitar_en_tile(mapa.npcs, x, y); }

// ====== CAMA ======

ToolCama::ToolCama(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    QFormLayout* form =
            armar_panel(panel, "Cama",
                        "Clic izquierdo: poner (el clic es la esquina superior izquierda). "
                        "Clic derecho: sacar.");
    this->ancho = armar_spin(panel, 1, LADO_MAXIMO_ELEMENTO, 1);
    this->alto = armar_spin(panel, 1, LADO_MAXIMO_ELEMENTO, 2);
    form->addRow("Ancho (tiles):", this->ancho);
    form->addRow("Alto (tiles):", this->alto);
}

void ToolCama::accion_principal(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.camas, x, y);
    mapa.camas.push_back(Cama{x, y, ajustar_lado(this->ancho->value(), x, mapa.ancho),
                              ajustar_lado(this->alto->value(), y, mapa.alto)});
}

void ToolCama::accion_secundaria(int x, int y, Mapa& mapa) {
    quitar_rect_en_tile(mapa.camas, x, y);
}

// ====== SET COMUNITARIO ======

ToolSetComunitario::ToolSetComunitario(QStackedWidget* pila_paneles): Tool(pila_paneles) {
    QWidget* panel = new QWidget();
    registrar_panel(panel);
    QFormLayout* form =
            armar_panel(panel, "Set comunitario",
                        "Clic izquierdo: poner (el clic es la esquina superior izquierda). "
                        "Clic derecho: sacar.");
    this->set = armar_combo(panel, SETS_COMUNITARIOS);
    this->ancho = armar_spin(panel, 1, LADO_MAXIMO_ELEMENTO, 1);
    this->alto = armar_spin(panel, 1, LADO_MAXIMO_ELEMENTO, 1);
    form->addRow("Set:", this->set);
    form->addRow("Ancho (tiles):", this->ancho);
    form->addRow("Alto (tiles):", this->alto);
}

void ToolSetComunitario::accion_principal(int x, int y, Mapa& mapa) {
    quitar_en_tile(mapa.sets_comunitarios, x, y);
    mapa.sets_comunitarios.push_back(
            SetComunitario{this->set->currentText().toStdString(), x, y,
                           ajustar_lado(this->ancho->value(), x, mapa.ancho),
                           ajustar_lado(this->alto->value(), y, mapa.alto)});
}

void ToolSetComunitario::accion_secundaria(int x, int y, Mapa& mapa) {
    quitar_rect_en_tile(mapa.sets_comunitarios, x, y);
}
