#include "pagingwidget.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <qhpaging.h>
#include <qhlineedit.h>
#include <qhlabel.h>
#include <qhwidgetzoom.h>
#include "generalwidget.h"

PagingWidget::PagingWidget(QWidget *parent) : QScrollArea(parent)
{
    auto *contentWidget = new QWidget;
    this->setWidget(contentWidget);
    this->setWidgetResizable(true);

    auto *ly = new QVBoxLayout(contentWidget);
    ly->setSpacing(26);

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("小型分页控件"), CODE_REFPOS);

        auto *paging = new QhPaging(Qt::AlignLeft);
        paging->setTotalNumber(50);
        paging->setPageSize(10);
        paging->setLabelTotalVisible(false);
        paging->setPageJumpVisible(false);
        paging->setPageSizeBoxVisible(false);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(paging, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("分页控件位置"), CODE_REFPOS);

        auto *paging1 = new QhPaging(Qt::AlignHCenter);
        paging1->setTotalNumber(50);
        paging1->setPageSize(10);
        paging1->setLabelTotalVisible(false);
        paging1->setPageJumpVisible(false);
        paging1->setPageSizeBoxVisible(false);

        auto *paging2 = new QhPaging(Qt::AlignRight);
        paging2->setTotalNumber(50);
        paging2->setPageSize(10);
        paging2->setLabelTotalVisible(false);
        paging2->setPageJumpVisible(false);
        paging2->setPageSizeBoxVisible(false);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(paging1, 1, 0);
        gly->addWidget(paging2, 2, 0);

        // gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 1, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("分页控件"), CODE_REFPOS);

        auto *labelDes = new QLabel(tr(R"(1.可以通过“设置”按钮测试分页功能；
2."10条/每页"等设置，会记录在磁盘中，下次打开时，可以再使用当前保存的页大小)"));
        labelDes->setStyleSheet("color: #333333; padding: 12px; border-radius: 6px; background: #E7E9EF;");

        auto *label = new QLabel(tr("数据总条数:"));
        auto *lineEdit = new QhLineEdit;
        lineEdit->setText("10");
        auto *button = GeneralWidget::createDefButton(tr("设置"));
        auto *topLy = new QHBoxLayout;
        topLy->addWidget(label);
        topLy->addWidget(lineEdit);
        topLy->addWidget(button);
        topLy->addStretch(1);
        topLy->setContentsMargins(0, 0, 0, 0);
        topLy->setSpacing(10);

        auto *paging = new QhPaging(Qt::AlignLeft);
        paging->setPageCode("test1"); // 设置页面编码，记录“条/每页”

        connect(button, &QPushButton::clicked, this, [=]() {
            // 设置数据总条数
            paging->setTotalNumber(lineEdit->text().toInt());
        });

        gly->addWidget(title, 0, 0, 1, 5);
        gly->addWidget(labelDes, 1, 0, 1, 5);
        gly->addLayout(topLy, 2, 0, 1, 5);
        gly->addWidget(paging, 3, 0, 1, 5);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 4);
        ly->addLayout(gly);
    }

    ly->addStretch(1);
    QhWidgetZoom::instance().zoomWidget(this);
}

void PagingWidget::enterPage()
{
    QhPage::enterPage();
}

void PagingWidget::leavePage()
{
    QhPage::leavePage();
}
