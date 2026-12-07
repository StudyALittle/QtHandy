#include "lineeditwidget.h"
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QValidator>
#include <QScrollArea>
#include <qhlabel.h>
#include <qhwidgetutil.h>
#include <qhlineedit.h>
#include <qhlineeditsearch.h>
#include <qhwidgetzoom.h>
#include "generalwidget.h"

LineEditWidget::LineEditWidget(QWidget *parent) : QWidget(parent)
{
    auto *sw = new QScrollArea;
    auto *w = new QWidget;
    sw->setWidget(w);
    sw->setWidgetResizable(true);

    auto *mly = new QVBoxLayout(this);
    mly->setContentsMargins(0, 0, 0, 0);
    mly->addWidget(sw);

    auto *ly = new QVBoxLayout(w);
    ly->setSpacing(26);

    // 样式参考qss/base.css文件的 [输入框]
    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("普通输入框"), CODE_REFPOS);

        auto *lineEdit = new QhLineEdit;
        lineEdit->setObjectName("LineEditNormal"); // qss style
        lineEdit->leftWidget()->setVisible(false);
        lineEdit->rightWidget()->setVisible(false);
        lineEdit->setMaximumWidth(300);
        lineEdit->setPlaceholderText(tr("普通文本输入框"));

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("文本校验输入框"), CODE_REFPOS);

        auto *lineEdit1 = new QhLineEdit;
        lineEdit1->leftWidget()->setVisible(false);
        lineEdit1->rightWidget()->setVisible(false);
        lineEdit1->setMaximumWidth(300);
        lineEdit1->setTextValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9a-zA-Z_]{1,30}$")));
        lineEdit1->setPlaceholderText(tr("输入[0-9a-zA-Z_]{1,30}，错误边框显示红色"));

        auto *lineEdit2 = new QhLineEdit;
        lineEdit2->leftWidget()->setVisible(false);
        lineEdit2->rightWidget()->setVisible(false);
        lineEdit2->setMaximumWidth(300);
        lineEdit2->setTextValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9a-zA-Z_]{1,30}$")), true);
        lineEdit2->setPlaceholderText(tr("输入[0-9a-zA-Z_]{1,30}，为空不显示错误"));

        gly->addWidget(title, 0, 0, 1, 3);
        gly->addWidget(lineEdit1, 1, 0);
        gly->addWidget(lineEdit2, 1, 1);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 2);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("图标行编辑器"), CODE_REFPOS);

        auto *lineEdit1 = new QhLineEdit;
        lineEdit1->setObjectName("LineEditLeft"); // qss style
        lineEdit1->leftWidget()->setVisible(true);
        lineEdit1->rightWidget()->setVisible(false);
        lineEdit1->leftWidget()->layout()->setContentsMargins(12, 0, 0, 0);
        lineEdit1->leftWidgetC<QhLineEditLeft *>()->label()->setFixedSize(16, 16);
        lineEdit1->resetMargin();
        lineEdit1->setMaximumWidth(300);
        lineEdit1->setPlaceholderText(tr("请输入文本"));

        auto *lineEdit2 = new QhLineEdit;
        lineEdit2->setObjectName("LineEditLeft2"); // qss style
        lineEdit2->leftWidget()->setVisible(true);
        lineEdit2->rightWidget()->setVisible(false);
        lineEdit2->leftWidget()->layout()->setContentsMargins(12, 0, 12, 0);
        lineEdit2->leftWidgetC<QhLineEditLeft *>()->label()->setFixedSize(16, 16);
        lineEdit2->resetMargin();
        lineEdit2->setTextValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9a-zA-Z_]{1,30}$")));
        lineEdit2->setPlaceholderText(tr("请输入文本[0-9a-zA-Z_]{1,30}"));
        lineEdit2->setMaximumWidth(300);

        gly->addWidget(title, 0, 0, 1, 3);
        gly->addWidget(lineEdit1, 1, 0);
        gly->addWidget(lineEdit2, 1, 1);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 2);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("密码框"), CODE_REFPOS);

        auto *lineEdit = new QhLineEdit;
        lineEdit->setObjectName("LineEditLeftPassword"); // qss style
        lineEdit->leftWidget()->setVisible(true);
        lineEdit->rightWidget()->setVisible(true);
        lineEdit->leftWidget()->layout()->setContentsMargins(12, 0, 0, 0);
        lineEdit->leftWidgetC<QhLineEditLeft *>()->label()->setFixedSize(20, 20);
        lineEdit->rightWidget()->layout()->setContentsMargins(0, 0, 12, 0);
        lineEdit->rightWidgetC<QhLineEditRight *>()->button()->setFixedSize(20, 20);
        lineEdit->rightWidgetC<QhLineEditRight *>()->setPasswdModeEnable(true);
        lineEdit->rightWidgetC<QhLineEditRight *>()->setPasswdMode(true);
        lineEdit->setPlaceholderText(tr("请输入密码"));
        lineEdit->setMaximumWidth(300);
        lineEdit->resetMargin();

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("搜索框"), CODE_REFPOS);

        auto *lineEdit = new QhLineEditSearch;
        lineEdit->setMaximumWidth(300);
        lineEdit->setPlaceholderText(tr("请输入文本"));

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("输入长度限制"), CODE_REFPOS);

        auto *lineEdit = new QhLineEdit(nullptr, new QhLineEditLeft);
        lineEdit->setObjectName("LineEditLeftLimit"); // qss style
        lineEdit->leftWidget()->setVisible(false);
        lineEdit->rightWidget()->setVisible(true);
        lineEdit->setTextValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9a-zA-Z_]{2,10}$")), true);
        lineEdit->setMaximumWidth(300);

        // length limit
        auto *labelLimit = lineEdit->rightWidgetC<QhLineEditLeft *>()->label();
        labelLimit->setText("0/10");
        connect(lineEdit, &QhLineEdit::textChanged, this, [labelLimit](const QString &text) {
            labelLimit->setText(QString("%1/10").arg(text.size()));
            labelLimit->adjustSize();
        });

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }
    ly->addStretch(1);

    QhWidgetZoom::instance().zoomWidget(this);
}

void LineEditWidget::enterPage()
{
    QhPage::enterPage();
}

void LineEditWidget::leavePage()
{
    QhPage::leavePage();
}
