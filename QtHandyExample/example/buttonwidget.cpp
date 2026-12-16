#include "buttonwidget.h"
#include <QTimer>
#include <QLayout>
#include <QGridLayout>
#include <QTextBrowser>
#include <qhpushbutton.h>
#include <qhloadingbutton.h>
#include <qhwidgetzoom.h>
#include <qhwidgetutil.h>
#include "generalwidget.h"

ButtonWidget::ButtonWidget(QWidget *parent) : QScrollArea(parent)
{
    auto createButton = [](const QString &name, const QString &qss) -> QPushButton * {
        auto *btn = new QPushButton(name);
        btn->setStyleSheet(QhWidgetZoom::instance().zoomQssPx(qss));
        return btn;
    };
    auto createCustomButton = [](const QString &name, const QString &qss) -> QhPushButton * {
        auto *btn = new QhPushButton(name);
        btn->setStyleSheet(QhWidgetZoom::instance().zoomQssPx(qss));
        return btn;
    };
    auto createLoadingButton = [](const QString &name, const QString &qss) -> QhLoadingButton * {
        auto *btn = new QhLoadingButton(name);
        btn->setStyleSheet(QhWidgetZoom::instance().zoomQssPx(qss));
        return btn;
    };

    auto *contentWidget = new QWidget;
    this->setWidget(contentWidget);
    this->setWidgetResizable(true);

    auto *ly = new QVBoxLayout(contentWidget);
    ly->setSpacing(26);
    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("普通按钮"), CODE_REFPOS);

        QString style1 =
            "QPushButton "
            "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: transparent; color: "
            "#606266; }\n"
            "QPushButton:hover"
            "{ color: #66B1FF; border-color: #DCDFE6; background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{ border-color: #66B1FF; }";
        QString style2 =
            "QPushButton "
            "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #409EFF; background: #409EFF; color: #FFFFFF; "
            "}\n"
            "QPushButton:hover"
            "{ border-color: #66B1FF; background: #66B1FF; }\n"
            "QPushButton:pressed"
            "{ background: #3787E5; }";
        QString style3 =
            "QPushButton "
            "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #E6A23C; background: #E6A23C; color: #FFFFFF; "
            "}\n"
            "QPushButton:hover"
            "{ border-color: #EBB563; background: #EBB563; }\n"
            "QPushButton:pressed"
            "{ background: #CF943C; }";
        QString style4 =
            "QPushButton "
            "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #F56C6C; background: #F56C6C; color: #FFFFFF; "
            "}\n"
            "QPushButton:hover"
            "{ border-color: #F78989; background: #F78989; }\n"
            "QPushButton:pressed"
            "{ background: #E35D5D; }";

        gly->addWidget(title, 0, 0, 1, 5);
        gly->addWidget(createButton(tr("线框按钮"), style1), 1, 0);
        gly->addWidget(createButton(tr("正常按钮"), style2), 1, 1);
        gly->addWidget(createButton(tr("警告按钮"), style3), 1, 2);
        gly->addWidget(createButton(tr("错误按钮"), style4), 1, 3);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 4);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("禁用按钮"), CODE_REFPOS);

        QString style1 =
            "QPushButton"
            "{ padding: 8px 12px; border-radius: 4px; }"
            "QPushButton:disabled"
            "{ background: #DCDFE6; border: 1px solid #CFD1D5; color: #989898; }";

        auto *btn = createButton(tr("禁用按钮"), style1);
        btn->setEnabled(false);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(btn, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("文本按钮"), CODE_REFPOS);

        QString style1 =
            "QPushButton "
            "{ padding: 0px; border: none; background: transparent; color: #3787E5; }\n"
            "QPushButton:hover"
            "{ color: #64A7F6; }\n"
            "QPushButton:pressed"
            "{ color: #307BD3; }";
        QString style2 =
            "QPushButton "
            "{ padding: 0px; border: none; background: transparent; color: #E35D5D; }\n"
            "QPushButton:hover"
            "{ color: #F47C7C; }\n"
            "QPushButton:pressed"
            "{ color: #C13D3D; }";

        gly->addWidget(title, 0, 0, 1, 3);
        gly->addWidget(createButton(tr("编辑文本"), style1), 1, 0);
        gly->addWidget(createButton(tr("删除文本"), style2), 1, 1);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 2);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("图标按钮"), CODE_REFPOS);

        QString style1 =
            "QPushButton "
            "{ "
            "   padding: 3px; border: none; border-radius: 4px; background: transparent; "
            "   image: url(:/resources/imgs/icon/edit.svg);"
            "}\n"
            "QPushButton:hover"
            "{ background: #F2F2F2; }\n"
            "QPushButton:pressed"
            "{ background: #E6E4E4; }";
        QString style2 =
            "QPushButton "
            "{ "
            "   border: none; background: transparent; "
            "   image: url(:/resources/imgs/icon/edit.svg);"
            "}\n"
            "QPushButton:hover"
            "{ image: url(:/resources/imgs/icon/edit_hover.svg); }\n"
            "QPushButton:pressed"
            "{ image: url(:/resources/imgs/icon/edit_pressed.svg); }";
        QString style3 =
            "QPushButton "
            "{ padding: 8px 12px; border: none; border-radius: 4px; background: #E3EFF4; color: #1296DB; }\n"
            "QPushButton:hover"
            "{ background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{ background: #DBE8EE; }";
        auto *btn1 = createButton("", style1);
        btn1->setFixedSize(20, 20);
        auto *btn2 = createButton("", style2);
        btn2->setFixedSize(20, 20);
        auto *btn3 = createButton("编辑", style3);
        btn3->setIcon(QIcon(":/resources/imgs/icon/edit.svg"));

        gly->addWidget(title, 0, 0, 1, 5);
        gly->addWidget(btn1, 1, 0);
        gly->addWidget(btn2, 1, 1);
        gly->addWidget(btn3, 1, 2);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 4);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("自定义图标按钮"), CODE_REFPOS);

        QString style1 =
            "QPushButton"
            "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: transparent; }\n"
            "QPushButton #LabelText"
            "{ color: #1296DB; }"
            "QPushButton #LabelText[qstate=\"hover\"]"
            "{ color: #26A5EC; }"
            "QPushButton #LabelText[qstate=\"pressed\"]"
            "{ color: #1373A8; }"
            "QPushButton #IconLeft"
            "{ image: url(:/resources/imgs/icon/edit.svg); }"
            "QPushButton #IconLeft[qstate=\"hover\"]"
            "{ image: url(:/resources/imgs/icon/edit_hover.svg); }"
            "QPushButton #IconLeft[qstate=\"pressed\"]"
            "{ image: url(:/resources/imgs/icon/edit_pressed.svg); }"
            "QPushButton:hover"
            "{ border-color: #DCDFE6; background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{  }";
        QString style3 =
            "QPushButton"
            "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: transparent; }\n"
            "QPushButton #LabelText"
            "{ color: #1296DB; }"
            "QPushButton #LabelText[qstate=\"hover\"]"
            "{ color: #26A5EC; }"
            "QPushButton #LabelText[qstate=\"pressed\"]"
            "{ color: #1373A8; }"
            "QPushButton #IconRight"
            "{ image: url(:/resources/imgs/icon/edit.svg); }"
            "QPushButton #IconRight[qstate=\"hover\"]"
            "{ image: url(:/resources/imgs/icon/edit_hover.svg); }"
            "QPushButton #IconRight[qstate=\"pressed\"]"
            "{ image: url(:/resources/imgs/icon/edit_pressed.svg); }"
            "QPushButton:hover"
            "{ border-color: #DCDFE6; background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{  }";
        // 内容靠左
        auto *btn1 = createCustomButton(tr("编辑"), style1);
        btn1->setImageMode(true);
        btn1->iconLeft()->setFixedSize(16, 16);
        btn1->iconRight()->setVisible(false);
        btn1->layout()->setSpacing(12);
        btn1->layout()->setContentsMargins(12, 0, 12, 0);
        btn1->setFixedSize(100, 36);
        // 内容居中
        auto *btn2 = createCustomButton(tr("编辑"), style1);
        btn2->setImageMode(true);
        btn2->iconLeft()->setFixedSize(16, 16);
        btn2->iconRight()->setVisible(false);
        {
            // Content centered
            auto *btnLy = static_cast<QHBoxLayout *>(btn2->layout());
            btnLy->insertStretch(0, 1);
            btnLy->addStretch(1);
            btnLy->setSpacing(6);
            btnLy->setContentsMargins(0, 0, 0, 0);
        }
        btn2->setFixedSize(80, 36);

        // 内容居中，图标靠右
        auto *btn3 = createCustomButton(tr("编辑"), style3);
        btn3->setImageMode(true);
        btn3->iconRight()->setFixedSize(16, 16);
        btn3->iconLeft()->setVisible(false);
        {
            // Content centered
            auto *btnLy = static_cast<QHBoxLayout *>(btn3->layout());
            btnLy->insertStretch(0, 1);
            btnLy->addStretch(1);
            btnLy->setSpacing(6);
            btnLy->setContentsMargins(0, 0, 0, 0);
        }
        btn3->setFixedSize(80, 36);

        gly->addWidget(title, 0, 0, 1, 5);
        gly->addWidget(btn1, 1, 0);
        gly->addWidget(btn2, 1, 1);
        gly->addWidget(btn3, 1, 2);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 3);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("加载按钮"), CODE_REFPOS);

        QString style1 =
            "QPushButton"
            "{ color: #1296DB; padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: "
            "transparent; }\n"
            "QPushButton #LabelText"
            "{ color: #1296DB; }"
            "QPushButton #LabelText[qstate=\"hover\"]"
            "{ color: #26A5EC; }"
            "QPushButton #LabelText[qstate=\"pressed\"]"
            "{ color: #1373A8; }"
            "QPushButton #LabelText[qstate=\"disabled\"]"
            "{ color: #333333; }"
            "QPushButton:hover"
            "{ color: #26A5EC; border-color: #DCDFE6; background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{ color: #1373A8; }";
        auto *btn1 = createLoadingButton(tr("加载"), style1);
        btn1->spinLeft()->setFixedSize(16, 16);
        connect(btn1, &QhLoadingButton::clicked, this, [btn1]() {
            btn1->start();
            btn1->setEnabled(false);
            btn1->setText(tr("加载中"));

            QTimer::singleShot(3000, btn1, [btn1]() {
                btn1->stop();
                btn1->setEnabled(true);
                btn1->setText(tr("加载"));
            });
        });
        btn1->setFixedSize(100, 36);

        auto *btn2 = createLoadingButton(tr("加载"), style1);
        btn2->spinLeft()->setFixedSize(16, 16);
        btn2->spinLeft()->setColor(Qt::red, Qt::transparent);
        connect(btn2, &QhLoadingButton::clicked, this, [btn2]() {
            btn2->start();
            btn2->setEnabled(false);
            btn2->setText(tr("加载中"));

            QTimer::singleShot(3000, btn2, [btn2]() {
                btn2->stop();
                btn2->setEnabled(true);
                btn2->setText(tr("加载"));
            });
        });
        btn2->setFixedSize(100, 36);

        QString toolTip =
            "延迟加载使用场景：\n"
            "请求操作时，不确定数据[返回时间]或[网络较差]等情况；\n"
            "如果数据返回时间间隔短，则不显示加载状态，用户基本无感知；\n"
            "如果数据返回时间间隔长，则显示加载状态，让用户可感知加载状态；";

        auto *btn3 = createLoadingButton(tr("延迟加载"), style1);
        btn3->spinLeft()->setFixedSize(16, 16);
        connect(btn3, &QhLoadingButton::clicked, this, [btn3]() {
            btn3->startDelay(2000, 2000);
            btn3->setEnabled(false);
            btn3->setText(tr("等待加载"));
            QTimer::singleShot(3000, btn3, [btn3]() { btn3->stop(); });
        });
        connect(btn3, &QhLoadingButton::spinStateChanged, this, [btn3](int newState, int oldState) {
            Q_UNUSED(oldState)
            if (newState == QhLoadingButton::Spinning) {
                btn3->setText(tr("加载中"));
            } else if (newState == QhLoadingButton::SpinClosed) {
                btn3->setEnabled(true);
                btn3->setText(tr("延迟加载"));
            }
        });
        btn3->setFixedSize(130, 36);
        btn3->setToolTip(toolTip);

        auto *btn4 = createLoadingButton(tr("提前关闭加载"), style1);
        btn4->spinLeft()->setFixedSize(16, 16);
        connect(btn4, &QhLoadingButton::clicked, this, [btn4]() {
            btn4->startDelay(2000, 2000);
            btn4->setEnabled(false);
            btn4->setText(tr("等待加载"));
            QTimer::singleShot(1000, btn4, [btn4]() { btn4->stop(); });
        });
        connect(btn4, &QhLoadingButton::spinStateChanged, this, [btn4](int newState, int oldState) {
            Q_UNUSED(oldState)
            if (newState == QhLoadingButton::Spinning) {
                btn4->setText(tr("加载中"));
            } else if (newState == QhLoadingButton::SpinClosed) {
                btn4->setEnabled(true);
                btn4->setText(tr("提前关闭加载"));
            }
        });
        btn4->setFixedSize(130, 36);
        btn4->setToolTip(toolTip);

        QString style5 =
            "QPushButton"
            "{ color: #1296DB; padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: "
            "transparent; }\n"
            "QPushButton #LabelText"
            "{ color: #1296DB; }"
            "QPushButton #LabelText[qstate=\"hover\"]"
            "{ color: #26A5EC; }"
            "QPushButton #LabelText[qstate=\"pressed\"]"
            "{ color: #1373A8; }"
            "QPushButton #LabelText[qstate=\"disabled\"]"
            "{ color: #333333; }"
            "QPushButton:hover"
            "{ color: #26A5EC; border-color: #DCDFE6; background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{ color: #1373A8; }"
            "QPushButton #IconLeft"
            "{ image: url(:/resources/imgs/icon/edit.svg); }"
            "QPushButton #IconLeft[qstate=\"hover\"]"
            "{ image: url(:/resources/imgs/icon/edit_hover.svg); }"
            "QPushButton #IconLeft[qstate=\"pressed\"]"
            "{ image: url(:/resources/imgs/icon/edit_pressed.svg); }"
            "QPushButton #IconLeft[qstate=\"disabled\"]"
            "{ image: url(); }";
        auto *btn5 = createLoadingButton(tr("加载"), style5);
        btn5->setImageMode(true);
        btn5->spinLeft()->setFixedSize(16, 16);
        btn5->iconRight()->setVisible(false);
        connect(btn5, &QhLoadingButton::clicked, this, [btn5]() {
            btn5->start();
            btn5->setEnabled(false);
            btn5->setText(tr("加载中"));

            QTimer::singleShot(3000, btn5, [btn5]() {
                btn5->stop(true);
                btn5->setEnabled(true);
                btn5->setText(tr("加载"));
            });
        });
        btn5->setFixedSize(100, 36);

        QString style6 =
            "QPushButton"
            "{ color: #1296DB; padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: "
            "transparent; }\n"
            "QPushButton #LabelText"
            "{ color: #1296DB; }"
            "QPushButton #LabelText[qstate=\"hover\"]"
            "{ color: #26A5EC; }"
            "QPushButton #LabelText[qstate=\"pressed\"]"
            "{ color: #1373A8; }"
            "QPushButton #LabelText[qstate=\"disabled\"]"
            "{ color: #1296DB; }"
            "QPushButton:hover"
            "{ color: #26A5EC; border-color: #DCDFE6; background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{ color: #1373A8; }"
            "QPushButton #IconLeft"
            "{ image: url(:/resources/imgs/icon/edit.svg); }"
            "QPushButton #IconLeft[qstate=\"hover\"]"
            "{ image: url(:/resources/imgs/icon/edit_hover.svg); }"
            "QPushButton #IconLeft[qstate=\"pressed\"]"
            "{ image: url(:/resources/imgs/icon/edit_pressed.svg); }"
            "QPushButton #IconLeft[spin=\"running\"]"
            "{ image: url(); }";
        auto *btn6 = createLoadingButton(tr("延迟加载"), style6);
        btn6->setImageMode(true);
        btn6->spinLeft()->setFixedSize(16, 16);
        btn6->iconRight()->setVisible(false);
        connect(btn6, &QhLoadingButton::clicked, this, [btn6]() {
            btn6->startDelay(2000, 2000);
            btn6->setEnabled(false);
            btn6->setText(tr("等待加载"));
            QTimer::singleShot(3000, btn6, [btn6]() { btn6->stop(true); });
        });
        connect(btn6, &QhLoadingButton::spinStateChanged, this, [btn6](int newState, int oldState) {
            Q_UNUSED(oldState)
            if (newState == QhLoadingButton::Spinning) {
                btn6->setText(tr("加载中"));
                btn6->spinLeft()->setProperty("spin", "running");
                QhWidgetUtil::updateQssStyle(btn6->spinLeft());
            } else if (newState == QhLoadingButton::SpinClosed) {
                btn6->setEnabled(true);
                btn6->setText(tr("延迟加载"));
                btn6->spinLeft()->setProperty("spin", "");
                QhWidgetUtil::updateQssStyle(btn6->spinLeft());
            }
        });
        btn6->setFixedSize(130, 36);

        gly->addWidget(title, 0, 0, 1, 7);
        gly->addWidget(btn1, 1, 0);
        gly->addWidget(btn2, 1, 1);
        gly->addWidget(btn3, 1, 2);
        gly->addWidget(btn4, 1, 3);
        gly->addWidget(btn5, 1, 4);
        gly->addWidget(btn6, 1, 5);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 6);
        ly->addLayout(gly);
    }
    ly->addStretch(1);

    QhWidgetZoom::instance().zoomWidget(this);
}

void ButtonWidget::enterPage()
{
    QhPage::enterPage();
}

void ButtonWidget::leavePage()
{
    QhPage::leavePage();
}
