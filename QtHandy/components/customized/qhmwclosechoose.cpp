#include "qhmwclosechoose.h"
#include "qhmwclosechoose_p.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

QhMWCloseChoosePrivate::QhMWCloseChoosePrivate(QhMWCloseChoose *mwClose) : mwCloseChoose(mwClose)
{
}

QhMWCloseChoosePrivate::~QhMWCloseChoosePrivate()
{
}

void QhMWCloseChoosePrivate::init()
{
    mwCloseChoose->setAttribute(Qt::WA_StyledBackground);
    widgetTitle = new QWidget;
    widgetTitle->setObjectName("widgetTitle");
    labelIcon = new QLabel;
    labelIcon->setObjectName("labelIcon");
    labelIcon->setFixedSize(16, 16);
    labelTitle = new QLabel(tr("关闭窗口"));
    labelTitle->setObjectName("labelTitle");
    buttonClose = new QPushButton;
    buttonClose->setObjectName("buttonClose");
    buttonClose->setFixedSize(16, 16);

    widgetContent = new QWidget;
    widgetContent->setObjectName("widgetContent");
    radioButtonExitApp = new QRadioButton(tr("退出程序"));
    radioButtonToTray = new QRadioButton(tr("最小化到托盘"));

    widgetBottom = new QWidget;
    widgetBottom->setObjectName("widgetBottom");
    checkBoxNoTip = new QCheckBox(tr("下次不再提示"));
    buttonOk = new QPushButton(tr("确定"));
    buttonOk->setObjectName("buttonOk");

    buttonGroup.addButton(radioButtonExitApp);
    buttonGroup.addButton(radioButtonToTray);

    auto *ly = new QVBoxLayout(mwCloseChoose);
    {
        layoutTitle = new QHBoxLayout(widgetTitle);
        layoutTitle->addWidget(labelIcon);
        layoutTitle->addWidget(labelTitle, 1);
        layoutTitle->addWidget(buttonClose);
        layoutTitle->setContentsMargins(12, 8, 12, 8);
        ly->addWidget(widgetTitle);
    }
    {
        layoutContent = new QHBoxLayout(widgetContent);
        layoutContent->addStretch(1);
        layoutContent->addWidget(radioButtonExitApp);
        layoutContent->addWidget(radioButtonToTray);
        layoutContent->addStretch(1);
        layoutContent->setSpacing(24);
        layoutContent->setContentsMargins(24, 24, 24, 24);
        ly->addWidget(widgetContent, 1);
    }
    {
        layoutBottom = new QHBoxLayout(widgetBottom);
        layoutBottom->addWidget(checkBoxNoTip, 1);
        layoutBottom->addWidget(buttonOk);
        layoutBottom->setContentsMargins(12, 8, 12, 8);
        ly->addWidget(widgetBottom);
    }
    ly->setContentsMargins(0, 0, 0, 0);
    ly->setSpacing(0);

    mwCloseChoose->setAttribute(Qt::WA_StyledBackground);

    mwCloseChoose->setResizeable(false);
    mwCloseChoose->setMoveable(true);
    mwCloseChoose->setMaxNormalAtTitleBar(false);
    mwCloseChoose->setTitleBar(widgetTitle);
    mwCloseChoose->setTitleBarEnableChilds({labelIcon, labelTitle});
    mwCloseChoose->initFramelessWindow();
    mwCloseChoose->setWindowTitle(labelTitle->text());

    connect(buttonOk, &QPushButton::clicked, this, [this]() { mwCloseChoose->accept(); });
    connect(buttonClose, &QPushButton::clicked, this, [this]() { mwCloseChoose->reject(); });
}

QhMWCloseChoose::QhMWCloseChoose(QWidget *parent) : QhFramelessDialog(parent), d(new QhMWCloseChoosePrivate(this))
{
    d->init();
}

QhMWCloseChoose::~QhMWCloseChoose()
{
}

void QhMWCloseChoose::setExitWay(Qh::ExitWay way)
{
    if (way == Qh::Exit_ToTray)
        d->radioButtonToTray->setChecked(true);
    else if (way == Qh::Exit_Program)
        d->radioButtonExitApp->setChecked(true);
}

Qh::ExitWay QhMWCloseChoose::exitWay() const
{
    return d->radioButtonToTray->isChecked() ? Qh::Exit_ToTray : Qh::Exit_Program;
}

bool QhMWCloseChoose::isExitTip() const
{
    return !d->checkBoxNoTip->isChecked();
}

QLabel *QhMWCloseChoose::labelIcon() const
{
    return d->labelIcon;
}

QLabel *QhMWCloseChoose::labelTitle() const
{
    return d->labelTitle;
}

QPushButton *QhMWCloseChoose::buttonOk() const
{
    return d->buttonOk;
}

QPushButton *QhMWCloseChoose::buttonClose() const
{
    return d->buttonClose;
}

QHBoxLayout *QhMWCloseChoose::layoutTitle() const
{
    return d->layoutTitle;
}

QHBoxLayout *QhMWCloseChoose::layoutContent() const
{
    return d->layoutContent;
}

QHBoxLayout *QhMWCloseChoose::layoutBottom() const
{
    return d->layoutBottom;
}
