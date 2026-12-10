#include "popupwidget.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextBlock>
#include <qhtextbrowser.h>
#include <qhlabel.h>
#include <qhfloating.h>
#include <qhmessagebox.h>
#include <qhwidgetzoom.h>
#include "generalwidget.h"

PopupWidget::PopupWidget(QWidget *parent) : QWidget(parent)
{
    auto createButton = [](const QString &name) -> QPushButton * {
        QString style =
            "QPushButton "
            "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: transparent; color: "
            "#606266; }\n"
            "QPushButton:hover"
            "{ color: #66B1FF; border-color: #DCDFE6; background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{ border-color: #66B1FF; }";

        auto *btn = new QPushButton(name);
        btn->setStyleSheet(QhWidgetZoom::instance().zoomQssPx(style));
        return btn;
    };

    auto *ly = new QVBoxLayout(this);
    ly->setSpacing(26);
    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("无边框弹窗"), CODE_REFPOS);

        auto *btnWay1 = createButton(tr("弹窗方式1"));
        connect(btnWay1, &QPushButton::clicked, this, []() {
            PopupWay1 dlg("PopupWay1");
            dlg.initFramelessWindow(12);
            // dlg.setBorderWidth(1);
            // dlg.setBorderColor(Qt::gray);
            dlg.setShadowWidth(8);
            dlg.exec();
        });

        auto *btnWay2 = createButton(tr("弹窗方式2"));
        connect(btnWay2, &QPushButton::clicked, this, []() { PopupWay2::exec("PopupWay2"); });

        auto *btnWay3 = createButton(tr("弹窗方式3"));
        connect(btnWay3, &QPushButton::clicked, this, []() {
            QhBasePopup dlg(tr("Flexible content"));
            auto *widget = new QWidget;
            {
                auto *gly = new QGridLayout(widget);
                gly->addWidget(new QLabel("name: "), 0, 0);
                gly->addWidget(new QLabel("Qh"), 0, 1);
                gly->addWidget(new QLabel("Description: "), 1, 0);
                gly->addWidget(new QLabel("Qh is a convenient component library"), 1, 1);
                gly->setContentsMargins(24, 24, 24, 24);
            }
            dlg.setContentWidget(widget);
            dlg.setButtons(QhBasePopup::ButtonOk);
            dlg.initFramelessWindow();
            dlg.exec();
        });

        gly->addWidget(title, 0, 0, 1, 3);
        gly->addWidget(btnWay1, 1, 0);
        gly->addWidget(btnWay2, 1, 1);
        gly->addWidget(btnWay3, 1, 2);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 3);
        ly->addLayout(gly);
    }

    {
        QhMessageBox::setRoundedBorder(12);

        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("消息提示框"), CODE_REFPOS);

        auto *btnInfo = createButton(tr("information"));
        connect(btnInfo, &QPushButton::clicked, this,
            []() { QhMessageBox::information(nullptr, tr("test"), "This is a information message"); });

        auto *btnWarn = createButton(tr("warning"));
        connect(btnWarn, &QPushButton::clicked, this,
            []() { QhMessageBox::warning(nullptr, tr("test"), "This is a warning message"); });

        auto *btnCritical = createButton(tr("critical"));
        connect(btnCritical, &QPushButton::clicked, this,
            []() { QhMessageBox::critical(nullptr, tr("test"), "This is a critical message"); });

        auto *btnCustom = createButton(tr("Custom display buttons"));
        connect(btnCustom, &QPushButton::clicked, this, []() {
            auto btn = QhMessageBox::information(nullptr, tr("test"), "This is custom display buttons",
                QhMessageBox::Buttons(QhMessageBox::ButtonOk | QhMessageBox::ButtonCancel));
            if (btn == QhMessageBox::ButtonOk) {
                QhMessageBox::information(nullptr, tr("prompt"), "The \"ok\" button has been clicked");
            } else if (btn == QhMessageBox::ButtonCancel) {
                QhMessageBox::information(nullptr, tr("prompt"), "The \"cancel\" button has been clicked");
            }
        });

        auto *btnTextBrowser = createButton(tr("Custom display content"));
        connect(btnTextBrowser, &QPushButton::clicked, this, [btnTextBrowser]() {
            auto *textBrowser = new QhTextBrowser;
            // 设置自定义内容
            textBrowser->setFixedSize(380, 200);
            textBrowser->setOpenLinks(false);
            textBrowser->setTextAlignment(Qt::AlignVCenter);
            textBrowser->setStyleSheet("border: none; padding: 24px;");
            textBrowser->append(R"(
                <p style='text-align:center'>
                    <span style="color:blue;font-weight:600;">提示: </span>
                    这是一个<span style="color:black;font-weight:500;">自定义富文本</span>
                    内容，点击
                    <a href="action://more">[详情]</a>
                    查看更多内容
                </p>)");
            // 设置文本行高
            textBrowser->setLineHeight(150);

            QhMessageBox dlg(textBrowser, nullptr);
            dlg.setIcon(QhMessageBox::Information);
            dlg.setTitle(tr("自定义内容"));
            dlg.setButtons(QhMessageBox::ButtonOk);

            connect(textBrowser, &QTextBrowser::anchorClicked, btnTextBrowser, [&dlg](const QUrl &url) {
                if (url.scheme() == "action" && url.host() == "more") {
                    dlg.reject();

                    QhMessageBox::information(nullptr, tr("提示"), tr("点击自定义富文本中的【刷新】按钮后处理"));
                }
            });

            dlg.exec();
        });

        gly->addWidget(title, 0, 0, 1, 6);
        gly->addWidget(btnInfo, 1, 0);
        gly->addWidget(btnWarn, 1, 1);
        gly->addWidget(btnCritical, 1, 2);
        gly->addWidget(btnCustom, 1, 3);
        gly->addWidget(btnTextBrowser, 1, 4);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 5);
        ly->addLayout(gly);
    }

    // Floating
    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("悬浮窗口"), CODE_REFPOS);

        auto *btn1 = createButton(tr("悬浮窗"));
        connect(btn1, &QPushButton::clicked, this, [btn1]() {
            auto *floating = new QhFloating;
            connect(floating, &QhFloating::closed, btn1, [floating]() { floating->deleteLater(); });

            floating->setStyleSheet("QhFloating { background: white; }");
            {
                auto *ly = new QVBoxLayout(floating);
                ly->addWidget(new QhLabel(tr("Click outside the window or lose focus to close the interface")));

                auto *btn = new QPushButton(tr("click close"));
                connect(btn, &QPushButton::clicked, btn1, [floating]() { emit floating->closed(); });
                ly->addWidget(btn);
            }
            // floating->setIgnoreWidgets({btn4});
            floating->adjustSize();
            floating->open(btn1->mapToGlobal(QPoint(0, btn1->height())));
        });

        auto *btn2 = createButton(tr("悬浮窗[基于父类显示]"));
        connect(btn2, &QPushButton::clicked, this, [this, btn2]() {
            static QhFloating *floating = nullptr;
            if (floating)
                return;

            floating = new QhFloating(this);
            connect(floating, &QhFloating::closed, floating, []() {
                floating->deleteLater();
                floating = nullptr;
            });

            floating->setStyleSheet("QhFloating { background: white; border-radius: 8px; }");
            {
                auto *ly = new QVBoxLayout(floating);
                ly->addWidget(new QhLabel(tr("Click outside the window or lose focus to close the interface")));

                auto *btn = new QPushButton(tr("click close"));
                connect(btn, &QPushButton::clicked, btn, []() { emit floating->closed(); });
                ly->addWidget(btn);
            }
            floating->setIgnoreWidgets({btn2});
            floating->adjustSize();
            floating->open(QPoint(btn2->x(), btn2->y() + btn2->height()));
        });

        gly->addWidget(title, 0, 0, 1, 3);
        gly->addWidget(btn1, 1, 0);
        gly->addWidget(btn2, 1, 1);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 2);
        ly->addLayout(gly);
    }

    ly->addStretch(1);
}

void PopupWidget::enterPage()
{
    QhPage::enterPage();
}

void PopupWidget::leavePage()
{
    QhPage::leavePage();
}

/********************* PopupWay1 *********************/
PopupWay1::PopupWay1(const QString &title, QWidget *parent) : QhBasePopup(title, parent)
{
    auto *w = new QWidget;
    w->setMinimumSize(200, 200);

    auto *label = new QLabel("Inherited from the QhBasePopup!");
    label->setAlignment(Qt::AlignCenter);

    auto *ly = new QVBoxLayout(w);
    ly->addWidget(label);
    ly->setContentsMargins(24, 24, 24, 24);

    this->setContentWidget(w);
}

bool PopupWay1::afterButtonOk()
{
    QhMessageBox::message(
        QhMessageBox::NoIcon, nullptr, tr("test"), "return false: do not close the window", QhMessageBox::ButtonOk);
    return false; // return false: do not close the window
}

bool PopupWay1::afterButtonCancel()
{
    return true;
}

bool PopupWay1::afterButtonClose()
{
    return true;
}

/********************* PopupWay2 *********************/
PopupWay2::PopupWay2(QWidget *parent) : QhBasePopupContent(parent)
{
    // QtHandyBasePopup as a container
    auto *ly = new QVBoxLayout(this);
    auto *label = new QhLabel("QtHandyBasePopup as a container");
    label->setAlignment(Qt::AlignCenter);
    ly->addWidget(label);
}

PopupWay2::~PopupWay2()
{
}

bool PopupWay2::exec(const QString &title)
{
    PopupWay2 content;

    QhBasePopup popup(title);
    popup.initFramelessWindow();
    popup.setContentWidget(&content);

    auto ret = (popup.exec() == QDialog::Accepted) ? true : false;
    popup.takeContentWidget();
    return ret;
}

bool PopupWay2::afterButtonOk()
{
    QhMessageBox::information(this, tr("test"), "return false: do not close the window");
    return false; // return false: do not close the window
}

bool PopupWay2::afterButtonCancel()
{
    return true;
}

bool PopupWay2::afterButtonClose()
{
    return true;
}
