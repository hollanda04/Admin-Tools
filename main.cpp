#include <QtWidgets>
#include <algorithm>

struct Host {
    QString name;
    QString ip;
    QString rackIp;
};
static bool hostLess(const Host &a, const Host &b) {
    bool aEmpty = a.name.trimmed().isEmpty();
    bool bEmpty = b.name.trimmed().isEmpty();
    if (aEmpty != bEmpty) return !aEmpty;
    return a.name.toLower() < b.name.toLower();
}

class HostWidget : public QFrame {
    Q_OBJECT
public:
    HostWidget(const Host &h, QWidget *parent = nullptr) : QFrame(parent), host(h) {
        setFrameShape(QFrame::StyledPanel);
        setFrameShadow(QFrame::Raised);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);

        auto *layout = new QHBoxLayout(this);
        layout->setContentsMargins(8, 8, 8, 8);
        layout->setSpacing(12);


        auto *iconLabel = new QLabel;
        QIcon compIcon = style()->standardIcon(QStyle::SP_ComputerIcon);
        iconLabel->setPixmap(compIcon.pixmap(32,32));
        layout->addWidget(iconLabel);


        auto *infoLayout = new QVBoxLayout;
        nameLabel = new QLabel(host.name.isEmpty() ? "(sem nome)" : host.name);
        nameLabel->setFont(QFont("Segoe UI", 10, QFont::Bold));
        ipLabel = new QLabel(QString("IP: %1    Rack IP: %2").arg(host.ip).arg(host.rackIp));
        infoLayout->addWidget(nameLabel);
        infoLayout->addWidget(ipLabel);
        layout->addLayout(infoLayout, 1);


        dotsButton = new QToolButton;
        dotsButton->setText("\u22EE"); // vertical ellipsis
        dotsButton->setPopupMode(QToolButton::InstantPopup);
        dotsButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
        auto *menu = new QMenu(dotsButton);
        auto *removeAct = menu->addAction("Remover host");
        auto *checkAct = menu->addAction("Checar conexão");
        dotsButton->setMenu(menu);
        layout->addWidget(dotsButton, 0, Qt::AlignTop | Qt::AlignRight);

        connect(removeAct, &QAction::triggered, this, &HostWidget::onRemove);
        connect(checkAct, &QAction::triggered, this, &HostWidget::onCheckConnection);

        setLayout(layout);
    }

    Host host;

signals:
    void removeRequested(HostWidget*);

private slots:
    void onRemove() { emit removeRequested(this); }
    void onCheckConnection() {   
        QString program;
        QStringList args;
#ifdef Q_OS_WIN
        program = "ping";
        args << "-n" << "1" << host.ip;
#else
        program = "ping";
        args << "-c" << "1" << host.ip;
#endif
        QProcess *proc = new QProcess(this);
        proc->start(program, args);
        auto *waitDlg = new QProgressDialog(QString("Checando %1...").arg(host.ip), "Cancelar", 0, 0, this);
        waitDlg->setWindowModality(Qt::WindowModal);
        waitDlg->setMinimumDuration(0);
        connect(waitDlg, &QProgressDialog::canceled, proc, &QProcess::kill);

        connect(proc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, proc, waitDlg]() {
                waitDlg->close();
                bool ok = (proc->exitCode() == 0);
                QString msg = ok ? QString("Host %1 está acessível.").arg(host.ip) : QString("Host %1 não respondeu.").arg(host.ip);
                QMessageBox::information(this, "Resultado da checagem", msg);
                proc->deleteLater();
                waitDlg->deleteLater();
            });

        connect(proc, &QProcess::errorOccurred, this, [this, proc, waitDlg](QProcess::ProcessError err){
            Q_UNUSED(err);
            waitDlg->close();
            QMessageBox::warning(this, "Erro", "Falha ao executar ping (comando não disponível?).");
            proc->deleteLater();
            waitDlg->deleteLater();
        });

        proc->start(program, args);
    }

private:
    QLabel *nameLabel;
    QLabel *ipLabel;
    QToolButton *dotsButton;
};

class MainWindow : public QWidget {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowTitle("Admin Tools V1.0");
        resize(760, 520);

        auto *mainLayout = new QVBoxLayout(this);


        auto *topRow = new QHBoxLayout;
        auto *title = new QLabel("<h2>Admin Tools V1.0</h2>");
        topRow->addWidget(title, 0, Qt::AlignLeft);


        searchEdit = new QLineEdit;
        searchEdit->setPlaceholderText("Buscar host por nome ou IP...");
        searchEdit->setClearButtonEnabled(true);
        searchEdit->setMinimumWidth(300);
        topRow->addStretch();
        topRow->addWidget(searchEdit);


        addButton = new QPushButton;
        addButton->setText("+");
        addButton->setFixedSize(34,34);
        topRow->addWidget(addButton);

        mainLayout->addLayout(topRow);


        scrollArea = new QScrollArea;
        scrollArea->setWidgetResizable(true);
        listWidgetContainer = new QWidget;
        listLayout = new QVBoxLayout(listWidgetContainer);
        listLayout->setAlignment(Qt::AlignTop);
        listLayout->setSpacing(8);
        listLayout->addStretch(); // keep items to top
        scrollArea->setWidget(listWidgetContainer);
        mainLayout->addWidget(scrollArea, 1);

        setLayout(mainLayout);


        connect(addButton, &QPushButton::clicked, this, &MainWindow::onAddHostDialog);
        connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::refreshDisplay);


        hosts.push_back({"Server1", "192.168.0.10", "10.0.0.1"});
        hosts.push_back({"", "192.168.0.50", "10.0.0.5"});
        hosts.push_back({"Workstation-A", "192.168.0.21", "10.0.0.2"});
        sortHosts();
        refreshDisplay();
    }

private slots:
    void onAddHostDialog() {
        QDialog dlg(this);
        dlg.setWindowTitle("Cadastrar host");
        auto *form = new QFormLayout(&dlg);
        QLineEdit nameEdit, ipEdit, rackEdit;
        form->addRow("Nome da máquina:", &nameEdit);
        form->addRow("IP:", &ipEdit);
        form->addRow("IP do rack:", &rackEdit);

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        form->addRow(buttons);
        connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

        if (dlg.exec() == QDialog::Accepted) {
            QString n = nameEdit.text().trimmed();
            QString ip = ipEdit.text().trimmed();
            QString rack = rackEdit.text().trimmed();
            if (n.isEmpty() && ip.isEmpty()) {
                QMessageBox::warning(this, "Campos obrigatórios", "Você deve preencher pelo menos o Nome da máquina ou o IP.");
                return;
            }
            Host h{n, ip, rack};
            hosts.push_back(h);
            sortHosts();
            refreshDisplay();
        }
    }

    void onRemoveHost(HostWidget *w) {

        auto res = QMessageBox::question(this, "Remover host", QString("Remover %1 ?").arg(w->host.name.isEmpty() ? w->host.ip : w->host.name));
        if (res == QMessageBox::Yes) {
            auto it = std::find_if(hosts.begin(), hosts.end(), [w](const Host &h){ return h.ip == w->host.ip && h.name == w->host.name && h.rackIp == w->host.rackIp; });
            if (it != hosts.end()) hosts.erase(it);
            refreshDisplay();
        }
    }

    void refreshDisplay() {
        QLayoutItem *child;
        while ((child = listLayout->takeAt(0)) != nullptr) {
            QWidget *w = child->widget();
            if (w) { w->deleteLater(); }
            delete child;
        }
        listLayout->addStretch();

        QString filter = searchEdit->text().trimmed().toLower();

        for (const Host &h : hosts) {
            bool matches = filter.isEmpty() || h.name.toLower().contains(filter) || h.ip.toLower().contains(filter) || h.rackIp.toLower().contains(filter);
            if (!matches) continue;
            HostWidget *hw = new HostWidget(h);
            listLayout->insertWidget(listLayout->count()-1, hw);
            connect(hw, &HostWidget::removeRequested, this, &MainWindow::onRemoveHost);
        }
    }

private:
    void sortHosts() {
        std::sort(hosts.begin(), hosts.end(), hostLess);
    }

    QLineEdit *searchEdit;
    QPushButton *addButton;
    QScrollArea *scrollArea;
    QWidget *listWidgetContainer;
    QVBoxLayout *listLayout;

    QVector<Host> hosts;
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}

#include "main.moc"
