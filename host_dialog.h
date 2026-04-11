#ifndef HOST_DIALOG_H
#define HOST_DIALOG_H

#include <QDialog>
#include "models.h"

class QComboBox;
class QRadioButton;
class QLineEdit;

class HostDialog : public QDialog {
    Q_OBJECT
public:
    explicit HostDialog(QWidget *parent = nullptr, const HostData &data = HostData());
    HostData getHostData() const;

private slots:
    void accept() override;

private:
    QComboBox *m_typeCombo;
    QRadioButton *m_dhcpRadio;
    QRadioButton *m_staticRadio;
    QLineEdit *m_ipv4Edit;
    QLineEdit *m_ipv6Edit;
    QLineEdit *m_hostEdit;
    HostData m_data;
};

#endif 
