#include "qhsystemtrayicon.h"
#include "qhsystemtrayicon_p.h"
#include <QDebug>
#include <QApplication>
#include <QScreen>
#ifdef Q_OS_WIN
#include <windows.h>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "Shell32.lib")
#endif

QList<QhSystemTrayIcon *> QhSystemTrayIconPrivate::s_systemTrayIcons;

#ifdef Q_OS_WIN
/// @brief 钩子回调函数
LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HC_ACTION) {
        if (wParam == WM_MOUSEMOVE) {
            MSLLHOOKSTRUCT *pMouseStruct = reinterpret_cast<MSLLHOOKSTRUCT *>(lParam);
            if (pMouseStruct) {
                QPoint globalPos(pMouseStruct->pt.x, pMouseStruct->pt.y);
                for (auto &tray : QhSystemTrayIconPrivate::s_systemTrayIcons) {
                    tray->setMouseInTray(tray->isVisible() && tray->geometryEx(globalPos).contains(globalPos));
                }
                // qDebug() << "mouse move to:" << globalPos;
            }
        }
    }
    // 将消息传递给钩子链的下一个钩子
    return CallNextHookEx(NULL, nCode, wParam, lParam);
}
#endif

//////////// QhSystemTrayIcon ///////////
QhSystemTrayIcon::QhSystemTrayIcon(QObject *parent) : QSystemTrayIcon(parent), d(new QhSystemTrayIconPrivate(this))
{
}

QhSystemTrayIcon::QhSystemTrayIcon(const QIcon &icon, QObject *parent) :
    QSystemTrayIcon(icon, parent), d(new QhSystemTrayIconPrivate(this))
{
    d->normalIcon = icon;
}

QhSystemTrayIcon::~QhSystemTrayIcon()
{
    for (auto &item : d->items) {
        item->deleteLater();
    }
    stopTrayMoveMessage();
}

void QhSystemTrayIcon::setItems(const QList<QhSystemTrayIconItem *> &items)
{
    d->items = items;
    if (items.isEmpty())
        return;

    if (!d->menu) {
        d->menu = new QMenu;
        d->menu->setObjectName("SystemTrayIconMenu");
        // d->menu->setStyleSheet("QMenu { background: red; margin: 12px; }");
        this->setContextMenu(d->menu);
    }

    for (auto &item : items) {
        if (item->isSeparator()) {
            d->menu->addSeparator();
            continue;
        }

        auto *action = new QAction(item->name());
        connect(action, &QAction::triggered, this, [this, item]() { emit itemClicked(item->id()); });
        d->menu->addAction(action);
    }
}

void QhSystemTrayIcon::setIcon(const QIcon &icon)
{
    d->normalIcon = icon;
    QSystemTrayIcon::setIcon(icon);
}

void QhSystemTrayIcon::setFlickerIcon(const QIcon &icon)
{
    d->flickerIcon = icon;
}

QhSystemTrayIconItem *QhSystemTrayIcon::item(int id)
{
    for (auto &item : d->items) {
        if (item->id() == id)
            return item;
    }
    return nullptr;
}

QIcon QhSystemTrayIcon::flickerIcon() const
{
    return d->flickerIcon;
}

void QhSystemTrayIcon::startFlickerIcon(int msec)
{
    if (!d->flickerTimer) {
        d->flickerTimer = new QTimer(this);
        connect(d->flickerTimer, &QTimer::timeout, this, [this]() {
            QSystemTrayIcon::setIcon(d->flickerState ? d->flickerIcon : d->normalIcon);
            d->flickerState = !(d->flickerState);
        });
    }
    d->flickerState = true;
    d->flickerTimer->start(msec);
}

void QhSystemTrayIcon::stopFlickerIcon()
{
    if (!d->flickerTimer)
        return;

    d->flickerTimer->stop();
    this->setIcon(d->normalIcon);
}

bool QhSystemTrayIcon::startTrayMoveMessage(bool bTimer, int ms)
{
#ifndef Q_OS_WIN
    bTimer = true;
#endif

    if (bTimer) {
        if (!d->timer) {
            d->timer = new QTimer;
            connect(d->timer, &QTimer::timeout, d.get(), &QhSystemTrayIconPrivate::onTimer);
        }
        d->timer->start(ms);
        return true;
    } else {
#ifdef Q_OS_WIN
        d->mouseHook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, GetModuleHandle(NULL), 0);
        return d->mouseHook != NULL;
#endif
        return false;
    }
}

void QhSystemTrayIcon::stopTrayMoveMessage()
{
    if (d->timer && d->timer->isActive())
        d->timer->stop();

#ifdef Q_OS_WIN
    if (d->mouseHook) {
        UnhookWindowsHookEx(d->mouseHook);
        d->mouseHook = NULL;
    }
#endif
}

QRect QhSystemTrayIcon::geometryEx(const QPoint &pos) const
{
#ifdef Q_OS_WIN
    return d->geometry(pos);
#else
    Q_UNUSED(pos)
    return systemTrayIcon->geometry();
#endif
}

void QhSystemTrayIcon::setMouseInTray(bool b)
{
    if (d->bMouseInTray == b)
        return;

    d->bMouseInTray = b;
    if (b)
        emit entered();
    else
        emit leaved();
}

QhSystemTrayIconPrivate::QhSystemTrayIconPrivate(QhSystemTrayIcon *sysTrayIcon) : systemTrayIcon(sysTrayIcon)
{
    //    qApp->installNativeEventFilter(this);
    s_systemTrayIcons.append(sysTrayIcon);
}

QhSystemTrayIconPrivate::~QhSystemTrayIconPrivate()
{
    for (int n = 0; n < s_systemTrayIcons.size(); ++n) {
        if (s_systemTrayIcons.at(n) == systemTrayIcon) {
            s_systemTrayIcons.removeAt(n);
            break;
        }
    }
}

QRect QhSystemTrayIconPrivate::geometry(const QPoint &pos)
{
#ifdef Q_OS_WIN
    if (!m_hwnd) {
        const wchar_t windowName[] = L"QTrayIconMessageWindow";
        m_hwnd = FindWindow(NULL, windowName);
    }

    if (!m_hwnd) {
        return QRect();
    }

    static const UINT q_uNOTIFYICONID = 0;

    NOTIFYICONIDENTIFIER nid;
    memset(&nid, 0, sizeof(nid));
    nid.cbSize = sizeof(nid);
    nid.hWnd = m_hwnd;
    nid.uID = q_uNOTIFYICONID;
    RECT rect;
    if (Shell_NotifyIconGetRect(&nid, &rect) == S_OK) {
        // auto result = QRect(rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top);
        // TODO: 在多显示器、不同缩放比例的混合环境下容易出错，需要完善
        QScreen *screen = QGuiApplication::screenAt(pos);
        qreal dpr = screen ? screen->devicePixelRatio() : 1.0;
        auto result = QRect(qRound(rect.left / dpr), qRound(rect.top / dpr), qRound((rect.right - rect.left) / dpr),
            qRound((rect.bottom - rect.top) / dpr));
        // qDebug() << "Pos: " << QCursor::pos() << " , Rect: " << result;
        return result;
    }
#endif
    return QRect();
}

void QhSystemTrayIconPrivate::onTimer()
{
    auto pos = QCursor::pos();
    QRect rect = systemTrayIcon->geometryEx(pos);
    systemTrayIcon->setMouseInTray(systemTrayIcon->isVisible() && rect.isValid() && rect.contains(pos));
}

//////////// QhSystemTrayIconItem ///////////
QhSystemTrayIconItem::QhSystemTrayIconItem(QObject *parent) : QObject(parent), d(new QhSystemTrayIconItemPrivate())
{
}

QhSystemTrayIconItem::QhSystemTrayIconItem(int id, const QString &name, QObject *parent) :
    QObject(parent), d(new QhSystemTrayIconItemPrivate())
{
    setId(id);
    setName(name);
}

QhSystemTrayIconItem::QhSystemTrayIconItem(bool bSeparator, QObject *parent) :
    QObject(parent), d(new QhSystemTrayIconItemPrivate())
{
    setSeparator(bSeparator);
}

QhSystemTrayIconItem::~QhSystemTrayIconItem()
{
}

bool QhSystemTrayIconItem::isSeparator() const
{
    return d->bSeparator;
}

int QhSystemTrayIconItem::id() const
{
    return d->id;
}

QString QhSystemTrayIconItem::name() const
{
    return d->name;
}

QAction *QhSystemTrayIconItem::action()
{
    return d->action;
}

void QhSystemTrayIconItem::setSeparator(bool b)
{
    d->bSeparator = b;
}

void QhSystemTrayIconItem::setId(int id)
{
    d->id = id;
}

void QhSystemTrayIconItem::setName(const QString &name)
{
    d->name = name;
}

void QhSystemTrayIconItem::setAction(QAction *action)
{
    d->action = action;
}

QhSystemTrayIconItemPrivate::QhSystemTrayIconItemPrivate()
{
}

QhSystemTrayIconItemPrivate::~QhSystemTrayIconItemPrivate()
{
}
