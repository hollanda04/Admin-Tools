#include "host_widget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QToolButton>
#include <QMenu>
#include <QProcess>
#include <QMessageBox>
#include <QIcon>

HostWidget::HostWidget(const HostData &data, QWidget *parent) : QFrame(parent), m_data(data) {
    setFrameShape(QFrame::StyledPanel);
    setFrameShadow(QFrame::Raised);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(12);

    m_iconLabel = new QLabel(this);
    m_iconLabel->setFixedSize(36, 36);
    layout->addWidget(m_iconLabel);

    auto *infoLayout = new QVBoxLayout;
    m_nameLabel = new QLabel(this);
    m_nameLabel->setFont(QFont("Segoe UI", 10, QFont::Bold));
    
    m_ipLabel = new QLabel(this);
    
    infoLayout->addWidget(m_nameLabel);
    infoLayout->addWidget(m_ipLabel);
    layout->addLayout(infoLayout, 1);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setFixedSize(16, 16);
    layout->addWidget(m_statusLabel);

    m_dotsButton = new QToolButton(this);
    m_dotsButton->setText("\u22EE"); 
    m_dotsButton->setPopupMode(QToolButton::InstantPopup);
    m_dotsButton->setToolButtonStyle(Qt::ToolButtonTextOnly);

    auto *menu = new QMenu(m_dotsButton);
    auto *actRemove = menu->addAction("Remover");
    auto *actEdit = menu->addAction("Editar");
    auto *actRefresh = menu->addAction("Refrescar");
    auto *actTest = menu->addAction("Testar");
    
    connect(actRemove, &QAction::triggered, this, &HostWidget::onRemove);
    connect(actEdit, &QAction::triggered, this, &HostWidget::onEdit);
    connect(actRefresh, &QAction::triggered, this, &HostWidget::onRefresh);
    connect(actTest, &QAction::triggered, this, &HostWidget::onTest);

    m_dotsButton->setMenu(menu);
    layout->addWidget(m_dotsButton, 0, Qt::AlignTop | Qt::AlignRight);

    setStatus(false); 
    updateData(data);
}

void HostWidget::updateData(const HostData &data) {
    m_data = data;
    updateUI();
}

void HostWidget::setStatus(bool online) {
    QString color = online ? "green" : "red";
    m_statusLabel->setStyleSheet(QString("QLabel { background-color: %1; border-radius: 8px; }").arg(color));
}

HostData HostWidget::getHostData() const {
    return m_data;
}

void HostWidget::updateUI() {
    m_nameLabel->setText(m_data.hostname);
    QString ipDisplay = m_data.ipv4.isEmpty() ? m_data.ipv6 : m_data.ipv4;
    m_ipLabel->setText(QString("Tipo de IP: %1 | IP: %2").arg(m_data.ipType).arg(ipDisplay));
    
    
    QString iconType = m_data.hostType;
    QString iconText = "?";
    if(iconType == "Desktop") iconText = "🖥️";
    else if(iconType == "Laptop") iconText = "💻";
    else if(iconType == "Workstation") iconText = "🖥️";
    else if(iconType == "Impressora") iconText = "🖨️";
    else if(iconType == "Servidor") iconText = "🗄️";
    else if(iconType == "Switch") iconText = "🖧";
    else if(iconType == "Roteador") iconText = "📶";
    else if(iconType == "Câmera de segurança") iconText = "📹";
    else if(iconType == "Dispositivo IoT") iconText = "💡";

    m_iconLabel->setText(iconText);
    QFont f = m_iconLabel->font();
    f.setPointSize(20);
    m_iconLabel->setFont(f);
}

void HostWidget::onRemove() {
    emit removeRequested(m_data);
}

void HostWidget::onEdit() {
    emit editRequested(m_data);
}

void HostWidget::onRefresh() {
    emit refreshRequested(m_data, this);
}

void HostWidget::onTest() {
    QString ip = m_data.ipv4.isEmpty() ? m_data.ipv6 : m_data.ipv4;
    if (ip.isEmpty()) ip = m_data.hostname;

    QProcess proc;
    QString command = QString("Test-Connection -ComputerName \"%1\" -Count 1 -Quiet").arg(ip);
    proc.start("powershell", QStringList() << "-Command" << command);
    proc.waitForFinished(-1);

    bool ok = proc.readAllStandardOutput().trimmed().toLower() == "true";
    QString msg = ok ? QString("O host %1 está online.").arg(m_data.hostname) : QString("O host %1 está offline ou não respondeu.").arg(m_data.hostname);
    
    QMessageBox::information(this, "Resultado do Teste", msg);
}
