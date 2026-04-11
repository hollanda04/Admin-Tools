#include "host_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QComboBox>
#include <QRadioButton>
#include <QLineEdit>
#include <QDialogButtonBox>
#include <QMessageBox>

HostDialog::HostDialog(QWidget *parent, const HostData &data) : QDialog(parent), m_data(data) {
    setWindowTitle(data.id == -1 ? "Adicionar Host" : "Editar Host");

    auto *form = new QFormLayout(this);

    m_typeCombo = new QComboBox(this);
    m_typeCombo->addItems({"Desktop", "Laptop", "Workstation", "Impressora", "Servidor", "Switch", "Roteador", "Câmera de segurança", "Dispositivo IoT"});
    if (!data.hostType.isEmpty()) m_typeCombo->setCurrentText(data.hostType);
    
    auto *ipTypeLayout = new QHBoxLayout;
    m_dhcpRadio = new QRadioButton("DHCP", this);
    m_staticRadio = new QRadioButton("Estático", this);
    ipTypeLayout->addWidget(m_dhcpRadio);
    ipTypeLayout->addWidget(m_staticRadio);
    
    if (data.ipType == "Estático") {
        m_staticRadio->setChecked(true);
    } else {
        m_dhcpRadio->setChecked(true);
    }

    m_ipv4Edit = new QLineEdit(data.ipv4, this);
    m_ipv6Edit = new QLineEdit(data.ipv6, this);
    m_hostEdit = new QLineEdit(data.hostname, this);

    form->addRow("Tipo de host:", m_typeCombo);
    form->addRow("Tipo de IP:", ipTypeLayout);
    form->addRow("IPV4:", m_ipv4Edit);
    form->addRow("IPV6:", m_ipv6Edit);
    form->addRow("Hostname:", m_hostEdit);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    form->addRow(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &HostDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

HostData HostDialog::getHostData() const {
    HostData d = m_data;
    d.hostType = m_typeCombo->currentText();
    d.ipType = m_staticRadio->isChecked() ? "Estático" : "DHCP";
    d.ipv4 = m_ipv4Edit->text().trimmed();
    d.ipv6 = m_ipv6Edit->text().trimmed();
    d.hostname = m_hostEdit->text().trimmed();
    return d;
}

void HostDialog::accept() {
    if (m_hostEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Erro", "O Hostname é obrigatório!");
        return;
    }

    if (m_staticRadio->isChecked()) {
        if (m_ipv4Edit->text().trimmed().isEmpty() && m_ipv6Edit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Erro", "Como o tipo de IP é Estático, ao menos IPV4 ou IPV6 devem ser preenchidos!");
            return;
        }
    }

    QDialog::accept();
}
