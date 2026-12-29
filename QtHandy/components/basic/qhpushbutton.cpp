#include "qhpushbutton.h"
#include "qhpushbutton_p.h"
#include <QStyleOptionButton>
#include <QPainter>
#include <QDebug>
#include <QHBoxLayout>
#include "qhwidgetutil.h"

QhPushButton::QhPushButton(QWidget *parent) : QPushButton(parent), d(new QhPushButtonPrivate(this))
{
    d->init(new QhLabel, new QhLabel);
}

QhPushButton::QhPushButton(const QString &text, QWidget *parent) :
    QPushButton(QString(), parent), d(new QhPushButtonPrivate(this))
{
    d->init(new QhLabel, new QhLabel);
    setText(text);
}

QhPushButton::QhPushButton(QWidget *iconLeft, QWidget *iconRight, const QString &text, QWidget *parent) :
    QPushButton(QString(), parent), d(new QhPushButtonPrivate(this))
{
    d->init(iconLeft, iconRight);
    setText(text);
}

QhPushButton::~QhPushButton()
{
}

bool QhPushButton::isImageMode() const
{
    return d->bImageMode;
}

QString QhPushButton::text() const
{
    return d->labelText->text();
}

QhLabel *QhPushButton::textLabel() const
{
    return d->labelText;
}

QWidget *QhPushButton::iconLeft() const
{
    return d->iconLeft;
}

QWidget *QhPushButton::iconRight() const
{
    return d->iconRight;
}

void QhPushButton::setImageMode(bool b)
{
    d->bImageMode = b;
    setIconLeftVisible(d->bIconLeftVisible);
    setIconRightVisible(d->bIconRightVisible);
    setLabelTextVisible(d->bLabelTextVisible);
    QPushButton::setText(b ? QString() : (d->labelText ? d->labelText->text() : QString()));
}

void QhPushButton::setIconLeftVisible(bool visible)
{
    d->bIconLeftVisible = visible;
    if (d->iconLeft)
        d->iconLeft->setVisible(visible && d->bImageMode);
}

void QhPushButton::setIconRightVisible(bool visible)
{
    d->bIconRightVisible = visible;
    if (d->iconRight)
        d->iconRight->setVisible(visible && d->bImageMode);
}

void QhPushButton::setLabelTextVisible(bool visible)
{
    d->bLabelTextVisible = visible;
    if (d->labelText)
        d->labelText->setVisible(visible && d->bImageMode);
}

void QhPushButton::setText(const QString &text)
{
    if (d->labelText)
        d->labelText->setText(text);

    if (!d->bImageMode) {
        QPushButton::setText(text);
    } else {
        this->adjustSize();
        this->update();
    }
}

void QhPushButton::attachPropertyState(const QString &value)
{
    d->attachState = value;
    this->setProperty("qstate", value);
    QhWidgetUtil::updateQssStyle(this);
}

void QhPushButton::paintEvent(QPaintEvent *e)
{
    QPushButton::paintEvent(e);

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);

    QStyleOptionButton option;
    initStyleOption(&option);

    auto state = d->currentState(option);
    QString strState = QhStyle::stateToString(state);
    if (!d->attachState.isEmpty()) {
        if (!strState.isEmpty())
            strState.append("-");
        strState.append(d->attachState);
    }

    if (d->iconLeft) {
        d->iconLeft->setProperty("qstate", strState);
        QhWidgetUtil::updateQssStyle(d->iconLeft);
    }

    if (d->labelText) {
        d->labelText->setProperty("qstate", strState);
        QhWidgetUtil::updateQssStyle(d->labelText);
    }

    if (d->iconRight) {
        d->iconRight->setProperty("qstate", strState);
        QhWidgetUtil::updateQssStyle(d->iconRight);
    }
}

QhPushButtonPrivate::QhPushButtonPrivate(QhPushButton *p) : p(p)
{
}

void QhPushButtonPrivate::init(QWidget *iconLeft, QWidget *iconRight)
{
    this->iconLeft = iconLeft;
    this->labelText = new QhLabel;
    this->iconRight = iconRight;

    iconLeft->setObjectName("IconLeft");
    labelText->setObjectName("LabelText");
    iconRight->setObjectName("IconRight");

    layout = new QHBoxLayout(p);
    layout->addWidget(iconLeft);
    layout->addWidget(labelText, 1);
    layout->addWidget(iconRight);
    layout->setContentsMargins(12, 0, 12, 0);
    layout->setSpacing(6);

    p->setImageMode(false);
}

QhStyle::PseudoState QhPushButtonPrivate::currentState(QStyleOptionButton &option)
{
    QhStyle::PseudoState state;
    if (!p->isEnabled()) { // disable
        state = QhStyle::SPS_Disabled;
    } else if ((option.state & QStyle::State_Sunken) == QStyle::State_Sunken) { // pressed
        state = QhStyle::SPS_Pressed;
    } else if ((option.state & QStyle::State_MouseOver) == QStyle::State_MouseOver) { // hover
        state = QhStyle::SPS_Hover;
    } else { // normal
        state = QhStyle::SPS_Normal;
    }
    return state;
}


QSize QhPushButton::sizeHint() const
{
    if (d->bImageMode /* && this->isVisible()*/) {
        QMargins mg = d->layout->contentsMargins();
        int spac = d->layout->spacing();
        int w = 0, h = 0;
        int bLeft = (d->iconLeft && d->bIconLeftVisible) ? 1 : 0;
        int bRight = (d->iconRight && d->bIconRightVisible) ? 1 : 0;
        int bText = (d->labelText && d->bLabelTextVisible) ? 1 : 0;
        int sum = bLeft + bRight + bText;

        w += (mg.left() + mg.right());
        if (sum == 3)
            w += (spac * 2);
        else if (sum == 2)
            w += (spac * 1);

        if (bLeft) {
            auto size = d->iconLeft->sizeHint();
            w += size.width();
            h = qMax(size.height(), h);
        }
        if (bRight) {
            auto size = d->iconRight->sizeHint();
            w += size.width();
            h = qMax(size.height(), h);
        }
        if (bText) {
            auto size = d->labelText->sizeHint();
            w += size.width();
            h = qMax(size.height(), h);
        }

        h += (mg.top() + mg.bottom());
        h = qMax(h, QPushButton::sizeHint().height());

        // qDebug() << "Hint w: " << w;
        return QSize(w, h);
    } else {
        return QPushButton::sizeHint();
    }
}

bool QhPushButton::isIconLeftVisible() const
{
    return d->bIconLeftVisible;
}

bool QhPushButton::isIconRightVisible() const
{
    return d->bIconRightVisible;
}

bool QhPushButton::isLabelTextVisible() const
{
    return d->bLabelTextVisible;
}

QHBoxLayout *QhPushButton::iconLayout()
{
    return d->layout;
}
