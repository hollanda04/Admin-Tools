#include "inventory_tab.h"
#include "host_dialog.h"
#include "host_widget.h"
#include "database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QScrollArea>
#include <QMessageBox>
#include <QProcess>

InventoryTab::InventoryTab(QWidget *parent) : QWidget(parent) {
    auto *mainLayout = new QVBoxLayout(this);

    auto *topRow = new QHBoxLayout;
    auto *btnAdd = new QPushButton("Adicionar", this);
    auto *btnRefreshAll = new QPushButton("Refrescar", this);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Buscar host...");
    m_searchEdit->setClearButtonEnabled(true);
    m_searchEdit->setMinimumWidth(200);

    topRow->addWidget(btnAdd);
    topRow->addWidget(btnRefreshAll);
    topRow->addStretch();
    topRow->addWidget(m_searchEdit);

    mainLayout->addLayout(topRow);

    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    
    m_listContainer = new QWidget(scrollArea);
    m_listLayout = new QVBoxLayout(m_listContainer);
    m_listLayout->setAlignment(Qt::AlignTop);
    m_listLayout->setSpacing(8);
    m_listLayout->addStretch(); // keep items to top

    scrollArea->setWidget(m_listContainer);
    mainLayout->addWidget(scrollArea, 1);

    connect(btnAdd, &QPushButton::clicked, this, &InventoryTab::onAddClicked);
    connect(btnRefreshAll, &QPushButton::clicked, this, &InventoryTab::onRefreshAllClicked);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &InventoryTab::onSearchChanged);

    loadHosts();
}

void InventoryTab::loadHosts() {
    m_hosts = DatabaseManager::instance().getAllHosts();
    populateList(m_searchEdit->text());
}

void InventoryTab::clearList() {
    
    QLayoutItem *child;
    while ((child = m_listLayout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            child->widget()->deleteLater();
        }
        delete child;
    }
    m_listLayout->addStretch();
}

void InventoryTab::populateList(const QString &filter) {
    clearList();
    QString f = filter.trimmed().toLower();

    for (const HostData &d : m_hosts) {
        if (!f.isEmpty() && !d.hostname.toLower().contains(f) && !d.ipv4.toLower().contains(f) && !d.ipv6.toLower().contains(f)) {
            continue;
        }

        auto *hw = new HostWidget(d, m_listContainer);
        connect(hw, &HostWidget::removeRequested, this, &InventoryTab::onHostRemove);
        connect(hw, &HostWidget::editRequested, this, &InventoryTab::onHostEdit);
        connect(hw, &HostWidget::refreshRequested, this, &InventoryTab::onHostRefresh);

        m_listLayout->insertWidget(m_listLayout->count() - 1, hw);
    }
}

void InventoryTab::onAddClicked() {
    HostDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        HostData d = dlg.getHostData();
        if (DatabaseManager::instance().addHost(d)) {
            loadHosts();
        } else {
            QMessageBox::warning(this, "Erro", "Não foi possível adicionar o host.");
        }
    }
}

void InventoryTab::onRefreshAllClicked() {
    for (int i = 0; i < m_listLayout->count() - 1; ++i) { 
        auto *itemItem = m_listLayout->itemAt(i);
        if (itemItem) {
            auto *hw = qobject_cast<HostWidget*>(itemItem->widget());
            if (hw) {
                onHostRefresh(hw->getHostData(), hw);
            }
        }
    }
}

void InventoryTab::onSearchChanged(const QString &text) {
    populateList(text);
}

void InventoryTab::onHostRemove(const HostData &data) {
    auto res = QMessageBox::question(this, "Remover", QString("Remover host %1?").arg(data.hostname));
    if (res == QMessageBox::Yes) {
        if (DatabaseManager::instance().removeHost(data.id)) {
            loadHosts();
        } else {
            QMessageBox::warning(this, "Erro", "Não foi possível remover o host.");
        }
    }
}

void InventoryTab::onHostEdit(const HostData &data) {
    HostDialog dlg(this, data);
    if (dlg.exec() == QDialog::Accepted) {
        HostData d = dlg.getHostData();
        if (DatabaseManager::instance().updateHost(d)) {
            loadHosts();
        } else {
            QMessageBox::warning(this, "Erro", "Não foi possível editar o host.");
        }
    }
}

void InventoryTab::onHostRefresh(const HostData &data, HostWidget *widget) {
    QString ip = data.ipv4.isEmpty() ? data.ipv6 : data.ipv4;
    if (ip.isEmpty()) ip = data.hostname;

    
    QProcess *proc = new QProcess(widget);
    QString command = QString("Test-Connection -ComputerName \"%1\" -Count 1 -Quiet").arg(ip);
    
    connect(proc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
        [proc, widget]() {
            bool ok = proc->readAllStandardOutput().trimmed().toLower() == "true";
            if (widget) {
                widget->setStatus(ok);
            }
            proc->deleteLater();
        }
    );

    proc->start("powershell", QStringList() << "-Command" << command);
}
