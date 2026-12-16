#include "texteditwidget.h"
#include <QVBoxLayout>
#include <qhlabel.h>
#include <qhtextedit.h>

TextEditWidget::TextEditWidget(QWidget *parent) : QScrollArea(parent)
{
    auto *contentWidget = new QWidget;
    this->setWidget(contentWidget);
    this->setWidgetResizable(true);

    auto *ly = new QVBoxLayout(contentWidget);
    {
        auto *label = new QhLabel("Normal TextEdit");
        label->setStyleSheet("font-size: 16px; font-weight: 600;");

        auto *textEdit = new QhTextEdit;
        textEdit->setObjectName("LineEditNormal"); // qss style

        ly->addWidget(label);
        ly->addWidget(textEdit);
    }

    {
        auto *label = new QhLabel("TextEdit  (length limit)");
        label->setStyleSheet("font-size: 16px; font-weight: 600;");

        auto *textEdit = new QhTextEdit;
        textEdit->setObjectName("LineEditLimit"); // qss style
        textEdit->setTextMaxLenght(30);

        ly->addWidget(label);
        ly->addWidget(textEdit);
    }

    ly->addStretch(1);
}

void TextEditWidget::enterPage()
{
    QhPage::enterPage();
}

void TextEditWidget::leavePage()
{
    QhPage::leavePage();
}
