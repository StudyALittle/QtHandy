#include "qhloadingbutton.h"
#include "qhloadingbutton_p.h"
#include <QHBoxLayout>

QhLoadingButton::QhLoadingButton(QWidget *parent) :
    QhPushButton(new QhSpin, new QhSpin, QString(), parent), d(new QhLoadingButtonPrivate(this))
{
    d->init();
}

QhLoadingButton::QhLoadingButton(const QString &text, QWidget *parent) :
    QhPushButton(new QhSpin, new QhSpin, text, parent), d(new QhLoadingButtonPrivate(this))
{
    d->init();
}

QhLoadingButton::~QhLoadingButton()
{
}

QhSpin *QhLoadingButton::spinLeft()
{
    return static_cast<QhSpin *>(this->iconLeft());
}

void QhLoadingButton::start(int ms)
{
    d->delayTime = 0;
    startSpin(ms);
}

void QhLoadingButton::startDelay(int delayTime, int minDisplayTime, int ms)
{
    d->delayTime = delayTime;
    d->minDisplayTime = minDisplayTime;
    d->spinTime = ms;

    if (d->delayTime <= 0) {
        start(ms);
    } else {
        setSpinState(WaitSpin);
        d->timer.start(delayTime);
    }
}

void QhLoadingButton::stop(bool bImageMode)
{
    d->bImageModeAtClose = bImageMode;
    if (d->delayTime <= 0) {
        stopSpin(d->bImageModeAtClose);
        return;
    }

    if (d->spinState == Spinning) {
        auto space = d->etimer.elapsed();
        if (space >= d->minDisplayTime) {
            stopSpin(d->bImageModeAtClose);
        } else {
            // 重新定时关闭
            d->timer.start(d->minDisplayTime - space);
        }
    } else {
        stopSpin(d->bImageModeAtClose);
    }
}

QhLoadingButton::SpinState QhLoadingButton::spinState() const
{
    return d->spinState;
}

void QhLoadingButton::setSpinState(SpinState state)
{
    if (d->spinState == state)
        return;

    auto oldState = d->spinState;
    d->spinState = state;
    emit spinStateChanged(d->spinState, oldState);
}

void QhLoadingButton::startSpin(int ms)
{
    this->setImageMode(true);
    spinLeft()->start(ms);
    setSpinState(Spinning);
}

void QhLoadingButton::stopSpin(bool bImageMode)
{
    this->setImageMode(bImageMode);
    spinLeft()->stop();
    setSpinState(SpinClosed);
    if (d->timer.isActive())
        d->timer.stop();
}

QhLoadingButtonPrivate::QhLoadingButtonPrivate(QhLoadingButton *loading) : loading(loading)
{
}

QhLoadingButtonPrivate::~QhLoadingButtonPrivate()
{
}

void QhLoadingButtonPrivate::init()
{
    auto *hy = loading->iconLayout();
    hy->setStretch(1, 0);
    hy->insertStretch(0, 1);
    hy->addStretch(1);

    loading->spinLeft()->setStyle(QhSpin::StyleDotSS);
    loading->spinLeft()->setFixedSize(12, 12);
    loading->spinLeft()->setMinWidth(4);
    loading->spinLeft()->setWidthRatio(0.2f);
    loading->spinLeft()->setStopDraw(false);
    // loading->textLabel()->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);

    timer.setSingleShot(true);
    connect(&timer, &QTimer::timeout, this, &QhLoadingButtonPrivate::onTimeout);
}

void QhLoadingButtonPrivate::onTimeout()
{
    if (spinState == QhLoadingButton::WaitSpin) {
        etimer.start();
        loading->startSpin(spinTime);
        loading->setSpinState(QhLoadingButton::Spinning);
    } else if (spinState == QhLoadingButton::Spinning) {
        loading->stopSpin(bImageModeAtClose);
    }
}

void QhLoadingButton::addMinWidth(int addWidth)
{
    auto *ly = this->layout();
    int space = ly ? ly->spacing() : 0;
    d->oldMinWidth = this->minimumWidth();
    this->setMinimumWidth(this->width() + (addWidth > 0 ? addWidth : spinLeft()->width()) + space);
}

void QhLoadingButton::restoreWidth()
{
    this->setMinimumWidth(d->oldMinWidth);
}
