#include <QApplication>
#include "mainwindow.h"
#include "database.h"
#include <QFileInfo>
#include <QDir>
#include <QMessageBox>

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    
    
    app.setStyle("Fusion");

    
    QString appDir = QCoreApplication::applicationDirPath();
    QString dbPath = QDir(appDir).filePath("hosts.db");
    
    if (!DatabaseManager::instance().initialize(dbPath)) {
        QMessageBox::critical(nullptr, "Erro Crítico", "Não foi possível inicializar o banco de dados da aplicação.");
        return -1;
    }

    MainWindow w;
    w.show();
    return app.exec();
}
