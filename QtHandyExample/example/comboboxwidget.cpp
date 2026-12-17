#include "comboboxwidget.h"
#include <QVBoxLayout>
#include <qhcombobox.h>
#include <qhmcombobox.h>
#include <qhlineedit.h>
#include <qhwidgetzoom.h>
#include "generalwidget.h"

ComboBoxWidget::ComboBoxWidget(QWidget *parent) : QScrollArea(parent)
{
    auto *contentWidget = new QWidget;
    this->setWidget(contentWidget);
    this->setWidgetResizable(true);

    auto *ly = new QVBoxLayout(contentWidget);
    ly->setSpacing(26);

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("下拉框"), CODE_REFPOS);

        auto *combox = new QhComboBox;
        combox->setMinimumWidth(200);
        combox->addItems({tr("百香果"), tr("橙子"), tr("香蕉"), tr("火龙果"), tr("西瓜")});

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(combox, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("下拉框可编辑"), CODE_REFPOS);

        auto *combox = new QhComboBox;
        combox->setMinimumWidth(200);
        combox->addItems({tr("百香果"), tr("橙子"), tr("香蕉"), tr("火龙果"), tr("西瓜")});
        auto *lineEditText = new QhLineEdit;
        lineEditText->setObjectName("lineEditText");
        lineEditText->installEventFilter(this);
        combox->setLineEdit(lineEditText);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(combox, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("下拉框可清空选项"), CODE_REFPOS);

        auto *combox = new QhComboBox;
        combox->setMinimumWidth(200);
        combox->addItems({tr("百香果"), tr("橙子"), tr("香蕉"), tr("火龙果"), tr("西瓜")});
        combox->setClearable(true);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(combox, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("多选下拉框"), CODE_REFPOS);

        auto *combox = new QhMComboBox;
        combox->setMinimumWidth(200);
        // combox->setClearable(true);
        combox->addItems({tr("百香果"), tr("橙子"), tr("香蕉"), tr("火龙果"), tr("西瓜")});
        for (int i = 0; i < 60; ++i) {
            combox->addItem(tr("其他%1").arg(i));
        }

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(combox, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }
    ly->addStretch(1);

    QhWidgetZoom::instance().zoomWidget(this);
}
