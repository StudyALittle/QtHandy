#include "checkboxwidget.h"
#include <QGridLayout>
#include <QLabel>
#include <qhcheckbox.h>
#include <qhwidgetzoom.h>
#include "generalwidget.h"

CheckBoxWidget::CheckBoxWidget(QWidget *parent) : QScrollArea(parent)
{
    auto *contentWidget = new QWidget;
    this->setWidget(contentWidget);
    this->setWidgetResizable(true);

    auto *ly = new QVBoxLayout(contentWidget);
    ly->setSpacing(26);

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("复选框基础用法"), CODE_REFPOS);

        gly->addWidget(title, 0, 0, 1, 4);
        gly->addWidget(new QhCheckBox(false, tr("选项1")), 1, 0);
        gly->addWidget(new QhCheckBox(false, tr("选项2")), 1, 1);
        gly->addWidget(new QhCheckBox(true, tr("选项3（不可通过界面操作修改状态）")), 1, 2);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 3);
        ly->addLayout(gly);
    }
    ly->addStretch(1);

    QhWidgetZoom::instance().zoomWidget(this);
}

void CheckBoxWidget::enterPage()
{
    QhPage::enterPage();
}

void CheckBoxWidget::leavePage()
{
    QhPage::leavePage();
}
