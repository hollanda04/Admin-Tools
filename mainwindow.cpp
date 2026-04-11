#include "mainwindow.h"
#include "inventory_tab.h"
#include "maintenance_tab.h"
#include "about_tab.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Admin Tools V1.0");
    resize(800, 600);

    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);

    auto *inventoryTab = new InventoryTab(this);
    auto *maintenanceTab = new MaintenanceTab(this);
    auto *aboutTab = new AboutTab(this);

    m_tabWidget->addTab(inventoryTab, "Inventário");
    m_tabWidget->addTab(maintenanceTab, "Manutenções");
    m_tabWidget->addTab(aboutTab, "Sobre");
}

MainWindow::~MainWindow() {}
