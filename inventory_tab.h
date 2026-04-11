#ifndef INVENTORY_TAB_H
#define INVENTORY_TAB_H

#include <QWidget>
#include <QVector>
#include "models.h"

class QLineEdit;
class QVBoxLayout;
class QScrollArea;
class HostWidget;

class InventoryTab : public QWidget {
    Q_OBJECT
public:
    explicit InventoryTab(QWidget *parent = nullptr);

public slots:
    void loadHosts();

private slots:
    void onAddClicked();
    void onRefreshAllClicked();
    void onSearchChanged(const QString &text);

    void onHostRemove(const HostData &data);
    void onHostEdit(const HostData &data);
    void onHostRefresh(const HostData &data, HostWidget *widget);

private:
    QLineEdit *m_searchEdit;
    QWidget *m_listContainer;
    QVBoxLayout *m_listLayout;
    QVector<HostData> m_hosts;
    
    void clearList();
    void populateList(const QString &filter = "");
};

#endif 
