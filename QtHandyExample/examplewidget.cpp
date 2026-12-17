#include "examplewidget.h"
#include <QLayout>
#include <QStackedWidget>
#include <QScrollArea>
#include <QApplication>
#include <QDebug>
#include <QCloseEvent>
#include <qhpushbutton.h>
#include <qhwidgetutil.h>
#include <qhwidgetzoom.h>
#include <qhbaseuiconfig.h>
#include <qhmwclosechoose.h>
#include <qhmessagebox.h>
#include "example/buttonwidget.h"
#include "example/checkboxwidget.cpp"
#include "example/datetimewidget.cpp"
#include "example/labelwidget.cpp"
#include "example/lineeditwidget.cpp"
#include "example/popupwidget.h"
#include "example/tablewidget.cpp"
#include "example/texteditwidget.cpp"
#include "example/pagingwidget.h"
#include "example/progressbarwidget.h"
#include "example/comboboxwidget.h"

enum SystemTrayID {
    SYSTRAY_Test1 = QhSystemTrayIcon::ID::CustomID + 1,
    SYSTRAY_Test2,
    SYSTRAY_Test3,
    SYSTRAY_Test4,
    SYSTRAY_Test5
};

NavbarProxy::NavbarProxy()
{
}

QWidget *NavbarProxy::createItemWidget(int level, QhNavbarItem *item)
{
    auto *btn = new QhPushButton(item->name());

    if (level == 1) {
        btn->setImageMode(true);
        btn->setObjectName("NavButtonL1");

        switch (item->id()) {
        case Basic: {
            btn->iconLeft()->setObjectName("IconBasic");
            break;
        }
        case Complex: {
            btn->iconLeft()->setObjectName("IconComplex");
            break;
        }
        case Custom: {
            btn->iconLeft()->setObjectName("IconCustom");
            break;
        }
        default:
            break;
        }
        QhWidgetUtil::updateQssStyle(btn->iconLeft());

        btn->iconLeft()->setFixedSize(16, 16);
        btn->iconRight()->setFixedSize(16, 16);
    } else if (level == 2) {
        btn->setImageMode(true);
        btn->setObjectName("NavButtonL2");
        btn->iconRight()->setVisible(false);
        btn->iconLeft()->setFixedWidth(16);
    }
    btn->layout()->setSpacing(12);
    btn->layout()->setContentsMargins(24, 6, 24, 6);
    btn->setFixedHeight(48);

    // No need for the icon on the right side
    if (item->childItems().isEmpty() || level == 2) {
        btn->iconRight()->setVisible(false);
    }
    connect(btn, &QhPushButton::clicked, this, [this, item]() { emit clicked(item->id()); });
    return btn;
}

void NavbarProxy::setItemChecked(QhNavbarItem *item, bool bChekced)
{
    Q_UNUSED(bChekced)

    updatePState(item);
}

bool NavbarProxy::checkedBefore(QhNavbarItem *currentItem, QhNavbarItem *willItem)
{
    return QhNavbarProxy::checkedBefore(currentItem, willItem);
}

void NavbarProxy::childExpand(QhNavbarItem *item, bool bExpand)
{
    Q_UNUSED(bExpand)

    updatePState(item);
}

void NavbarProxy::updatePState(QhNavbarItem *item)
{
    if (!item)
        return;

    auto *parentItem = navbar()->parentItem(item->id());
    if (parentItem) {
        // level 2 button
        updatePStateL2(parentItem, item);
    } else {
        // level 1 button
        updatePStateL1(item);
    }
}

void NavbarProxy::updatePStateL1(QhNavbarItem *item)
{
    if (!item)
        return;

    if (item->childItems().isEmpty()) {
        item->widgetConvert<QhPushButton>()->attachPropertyState(item->isChecked() ? "checked" : "");
    } else {
        bool bChildChecked = this->navbar()->isChildChecked(item);

        if (item->isChildExpand()) {
            item->widgetConvert<QhPushButton>()->attachPropertyState(bChildChecked ? "expand-child-checked" : "expand");
        } else {
            item->widgetConvert<QhPushButton>()->attachPropertyState(bChildChecked ? "child-checked" : "");
        }
    }
}

void NavbarProxy::updatePStateL2(QhNavbarItem *parentItem, QhNavbarItem *item)
{
    if (!item)
        return;

    updatePStateL1(parentItem);
    item->widgetConvert<QhPushButton>()->attachPropertyState(item->isChecked() ? "checked" : "");
}

ExampleWidget::ExampleWidget(QWidget *parent) : QhFramelessWidget(parent)
{
    this->setObjectName("ExampleWidget");

    auto *buttonClose = new QhPushButton;
    buttonClose->setObjectName("buttonClose");
    buttonClose->setFixedSize(20, 20);
    auto *buttonMin = new QhPushButton;
    buttonMin->setObjectName("buttonMin");
    buttonMin->setFixedSize(20, 20);

    connect(buttonClose, &QPushButton::clicked, this, [this]() { this->close(); });
    connect(buttonMin, &QPushButton::clicked, this, [this]() { this->showMinimized(); });

    m_appName = QString(tr("QtHandy示例"));
    auto *widgetTitle = new QWidget;
    widgetTitle->setObjectName("widgetTitle");
    auto *labelTitle = new QhLabel(m_appName);
    labelTitle->setObjectName("labelTitle");
    auto *widgetLeft = new QWidget;
    widgetLeft->setObjectName("widgetLeft");
    widgetLeft->setMinimumWidth(200);
    // auto *scrollArea = new QScrollArea;
    auto *stackedWidget = new QStackedWidget;
    stackedWidget->setObjectName("stackedWidget");
    this->setStackedWidget(stackedWidget);
    // scrollArea->setWidget(stackedWidget);
    // scrollArea->setWidgetResizable(true);

    auto *widgetBreadcrumb = new QWidget;
    widgetBreadcrumb->setObjectName("widgetBreadcrumb");
    m_labelBreadcrumb1 = new QLabel;
    m_labelBreadcrumb1->setObjectName("labelBreadcrumb1");
    auto *labelBreadcrumbSeparator = new QLabel("/");
    labelBreadcrumbSeparator->setObjectName("labelBreadcrumbSeparator");
    m_labelBreadcrumb2 = new QLabel;
    m_labelBreadcrumb2->setObjectName("labelBreadcrumb2");

    auto *lyTitle = new QHBoxLayout(widgetTitle);
    lyTitle->addWidget(labelTitle);
    lyTitle->addStretch(1);
    lyTitle->addWidget(buttonMin);
    lyTitle->addWidget(buttonClose);
    lyTitle->setSpacing(12);
    lyTitle->setContentsMargins(24, 16, 24, 16);

    auto *lyBreadcrumb = new QHBoxLayout(widgetBreadcrumb);
    lyBreadcrumb->addWidget(m_labelBreadcrumb1);
    lyBreadcrumb->addWidget(labelBreadcrumbSeparator);
    lyBreadcrumb->addWidget(m_labelBreadcrumb2);
    lyBreadcrumb->addStretch(1);

    auto *lyLeft = new QVBoxLayout(widgetLeft);

    auto *lyRight = new QVBoxLayout;
    lyRight->addWidget(widgetBreadcrumb);
    lyRight->addWidget(stackedWidget, 1);
    lyRight->setContentsMargins(12, 12, 12, 12);
    lyRight->setSpacing(12);

    auto *lyContent = new QHBoxLayout;
    lyContent->addWidget(widgetLeft);
    lyContent->addLayout(lyRight, 1);
    lyContent->setContentsMargins(0, 0, 0, 0);
    lyContent->setSpacing(0);

    auto *ly = new QVBoxLayout(this);
    ly->addWidget(widgetTitle);
    ly->addLayout(lyContent, 1);
    ly->setContentsMargins(0, 0, 0, 0);
    ly->setSpacing(0);

    initNavbar();
    lyLeft->addWidget(m_navbar);
    lyLeft->addStretch(1);
    lyLeft->setContentsMargins(0, 16, 0, 0);
    lyLeft->setSpacing(0);

    initSystemTrayIcon();

    // init frameless windows
    this->setAttribute(Qt::WA_StyledBackground);
    this->setTitleBar(widgetTitle);
    this->setTitleBarEnableChilds({labelTitle});
    this->setMoveable(true);
    this->setResizeable(true);
    this->setShadowWidth(0);
    this->initFramelessWindow();

    this->setWindowTitle(m_appName);

    QhWidgetZoom::instance().zoomWidget(this);
}

ExampleWidget::~ExampleWidget()
{
    if (m_systemTrayIcon) {
        m_systemTrayIcon->hide();
        delete m_systemTrayIcon;
    }
}

void ExampleWidget::initNavbar()
{
    m_navbar = new QhNavbar(QhNavbar::Vertical, QhNavbar::Top, new NavbarProxy);
    m_navbar->setItems({new QhNavbarItem(NavbarProxy::Basic, tr("基础控件"),
                            {
                                new QhNavbarItem(NavbarProxy::Basic_Button, tr("按钮")),
                                new QhNavbarItem(NavbarProxy::Basic_CheckBox, tr("复选框")),
                                new QhNavbarItem(NavbarProxy::Basic_ComboBox, tr("下拉框")),
                                new QhNavbarItem(NavbarProxy::Basic_Label, tr("标签")),
                                new QhNavbarItem(NavbarProxy::Basic_LineEdit, tr("行编辑器")),
                                new QhNavbarItem(NavbarProxy::Basic_TextEdit, tr("文本编辑器")),
                                new QhNavbarItem(NavbarProxy::Basic_ProgressBar, tr("进度条")),
                            }),
        new QhNavbarItem(NavbarProxy::Complex, tr("复杂控件"),
            QList<QhNavbarItem *>{
                new QhNavbarItem(NavbarProxy::Complex_DataTime, tr("日期时间")),
                new QhNavbarItem(NavbarProxy::Complex_Table, tr("表格")),
                new QhNavbarItem(NavbarProxy::Complex_Paging, tr("分页")),
            }),
        new QhNavbarItem(NavbarProxy::Custom, tr("自定义控件"),
            QList<QhNavbarItem *>{
                new QhNavbarItem(NavbarProxy::Custom_Popup, tr("弹窗")),
            })});

    m_navbar->setMinimumWidth(166);
    m_navbar->setItemSpace(2, QhNavbarItem::INVALIDID, 1);
    connect(m_navbar, &QhNavbar::itemChecked, this, [this](qint64 id) { enterPage(id); });

    // default page
    m_navbar->setChecked(NavbarProxy::Basic_Button);
    ExampleWidget::enterPage(NavbarProxy::Basic_Button);
}

void ExampleWidget::initSystemTrayIcon()
{
    if (QhBaseUIConfig::instance().exitWay() == Qh::Exit_ToTray)
        qApp->setQuitOnLastWindowClosed(false);

    m_systemTrayIcon = new QhSystemTrayIcon(QIcon(":/resources/app.ico"), this);
    QIcon ficon(":/resources/app2.ico");
    m_systemTrayIcon->setFlickerIcon(ficon);

    m_systemTrayIcon->setToolTip(m_appName);
    m_systemTrayIcon->setItems({new QhSystemTrayIconItem(QhSystemTrayIcon::ExitProgram, tr("退出程序")),
        new QhSystemTrayIconItem(QhSystemTrayIcon::OpenMainWindow, tr("打开主窗口")), new QhSystemTrayIconItem(true),
        new QhSystemTrayIconItem(SYSTRAY_Test1, tr("开启图标闪烁")),
        new QhSystemTrayIconItem(SYSTRAY_Test2, tr("关闭图标闪烁")),
        new QhSystemTrayIconItem(SYSTRAY_Test3, tr("开启鼠标消息")),
        new QhSystemTrayIconItem(SYSTRAY_Test4, tr("停止鼠标消息")),
        new QhSystemTrayIconItem(SYSTRAY_Test5, tr("测试"))});

    connect(m_systemTrayIcon, &QhSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason != QSystemTrayIcon::Trigger)
            return;
        QhWidgetUtil::activateWindow(this, this->oldWindowState());
    });

    connect(m_systemTrayIcon, &QhSystemTrayIcon::itemClicked, this, [this](int id) {
        switch (id) {
        case QhSystemTrayIcon::ExitProgram: {
            m_bExitApp = true;
            qApp->setQuitOnLastWindowClosed(true);
            qApp->exit();
            break;
        }
        case QhSystemTrayIcon::OpenMainWindow: {
            QhWidgetUtil::activateWindow(this, this->oldWindowState());
            break;
        }
        case SYSTRAY_Test1: {
            m_systemTrayIcon->startFlickerIcon(500);
            break;
        }
        case SYSTRAY_Test2: {
            m_systemTrayIcon->stopFlickerIcon();
            break;
        }
        case SYSTRAY_Test3: {
            if (m_systemTrayIcon->startTrayMoveMessage()) {
                qInfo() << "systemTrayIcon startTrayMoveMessage success";
            } else {
                qInfo() << "systemTrayIcon startTrayMoveMessage error";
            }
            break;
        }
        case SYSTRAY_Test4: {
            m_systemTrayIcon->stopTrayMoveMessage();
            break;
        }
        case SYSTRAY_Test5: {
            QhMessageBox::information(nullptr, tr("info"), tr("QhSystemTrayIcon item 'Test' clicked"));
            break;
        }
        default:
            break;
        }
    });
    connect(m_systemTrayIcon, &QhSystemTrayIcon::entered, this,
        []() { qDebug() << "systemTrayIcon startTrayMoveMessage mouse entered"; });
    connect(m_systemTrayIcon, &QhSystemTrayIcon::leaved, this,
        []() { qDebug() << "systemTrayIcon startTrayMoveMessage mouse leaved"; });
    m_systemTrayIcon->show();
}

QWidget *ExampleWidget::enterPage(qint64 id)
{
    auto *page = QhPageManager::enterPage(id);
    if (!page)
        return nullptr;

    auto *item = m_navbar->item(id);
    auto *pitem = m_navbar->parentItem(id);
    if (pitem && item) { // level2 button
        m_labelBreadcrumb1->setText(pitem->widgetConvert<QhPushButton>()->text());
        m_labelBreadcrumb2->setText(item->widgetConvert<QhPushButton>()->text());
    }
    return page;
}

QWidget *ExampleWidget::createPage(qint64 id)
{
    switch (id) {
    case NavbarProxy::Basic_Button:
        return new ButtonWidget;
    case NavbarProxy::Basic_CheckBox:
        return new CheckBoxWidget;
    case NavbarProxy::Basic_ComboBox:
        return new ComboBoxWidget;
    case NavbarProxy::Basic_Label:
        return new LabelWidget;
    case NavbarProxy::Basic_LineEdit:
        return new LineEditWidget;
    case NavbarProxy::Basic_TextEdit:
        return new TextEditWidget;
    case NavbarProxy::Basic_ProgressBar:
        return new ProgressBarWidget;

    case NavbarProxy::Complex_DataTime:
        return new DateTimeWidget;
    case NavbarProxy::Complex_Table:
        return new TableWidget;
    case NavbarProxy::Complex_Paging:
        return new PagingWidget;

    case NavbarProxy::Custom_Popup:
        return new PopupWidget;
    default:
        break;
    }
    return nullptr;
}

void ExampleWidget::closeEvent(QCloseEvent *event)
{
    if (m_bExitApp) {
        QhFramelessWidget::closeEvent(event);
        return;
    }

    if (QhBaseUIConfig::instance().isExitTip()) {
        QhMWCloseChoose dlg;
        dlg.setExitWay(QhBaseUIConfig::instance().exitWay());
        dlg.setFixedSize(400, 220);
        QhWidgetZoom::instance().zoomWidget(&dlg);
        if (dlg.exec() != QDialog::Accepted) {
            event->ignore();
            return;
        }
        auto exitWay = dlg.exitWay();
        QhBaseUIConfig::instance().setExitTip(dlg.isExitTip());
        QhBaseUIConfig::instance().setExitWay(exitWay);
        QhBaseUIConfig::instance().save();
        qApp->setQuitOnLastWindowClosed(exitWay != Qh::Exit_ToTray);
    }

    if (QhBaseUIConfig::instance().exitWay() == Qh::Exit_ToTray) {
        this->hide();
        event->accept();
    } else {
        m_bExitApp = true;
        QhFramelessWidget::closeEvent(event);
    }
}
