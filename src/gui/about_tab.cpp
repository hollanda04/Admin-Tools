#include "about_tab.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QFont>

AboutTab::AboutTab(QWidget *parent) : QWidget(parent) {
    auto *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(20);

    auto *descLabel = new QLabel("Ferramentas do Administrador é um software voltado para administração de redes com foco em analistas de suporte de nível 1, simplificando e otimizando trabalhos manuais e monótonos", this);
    descLabel->setWordWrap(true);
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setMaximumWidth(600);
    QFont font = descLabel->font();
    font.setPointSize(11);
    descLabel->setFont(font);

    auto *devLabel = new QLabel("Software desenvolvido por Lucas de Hollanda", this);
    devLabel->setAlignment(Qt::AlignCenter);
    QFont boldFont = devLabel->font();
    boldFont.setPointSize(10);
    boldFont.setBold(true);
    devLabel->setFont(boldFont);

    auto *linkLabel = new QLabel("<a href=\"https://biolink.info/enghollanda\">https://biolink.info/enghollanda</a>", this);
    linkLabel->setAlignment(Qt::AlignCenter);
    linkLabel->setOpenExternalLinks(true);

    layout->addWidget(descLabel);
    layout->addWidget(devLabel);
    layout->addWidget(linkLabel);
}
