#include "maintenance_tab.h"
#include <QVBoxLayout>
#include <QLabel>

MaintenanceTab::MaintenanceTab(QWidget *parent) : QWidget(parent) {
    auto *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    auto *label = new QLabel("Disponível em breve na versão 1.1", this);
    QFont f = label->font();
    f.setPointSize(14);
    f.setBold(true);
    label->setFont(f);
    layout->addWidget(label);
}
