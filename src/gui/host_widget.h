#ifndef HOST_WIDGET_H
#define HOST_WIDGET_H

#include <QFrame>
#include "models.h"

class QLabel;
class QToolButton;

class HostWidget : public QFrame {
    Q_OBJECT
public:
    explicit HostWidget(const HostData &data, QWidget *parent = nullptr);
    void updateData(const HostData &data);
    void setStatus(bool online);
    HostData getHostData() const;

signals:
    void removeRequested(const HostData &data);
    void editRequested(const HostData &data);
    void refreshRequested(const HostData &data, HostWidget *widget);
    
private slots:
    void onRemove();
    void onEdit();
    void onRefresh();
    void onTest();

private:
    HostData m_data;
    QLabel *m_iconLabel;
    QLabel *m_nameLabel;
    QLabel *m_ipLabel;
    QLabel *m_statusLabel;
    QToolButton *m_dotsButton;

    void updateUI();
    QString getIconName(const QString &type);
};

#endif 
