#ifndef QHLOADINGBUTTON_P_H
#define QHLOADINGBUTTON_P_H

#include <QTimer>
#include <QElapsedTimer>
#include "qhloadingbutton.h"

class QhLoadingButtonPrivate : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(QhLoadingButtonPrivate)

public:
    QhLoadingButtonPrivate(QhLoadingButton *loading);
    ~QhLoadingButtonPrivate();

    void init();

    QTimer timer;
    QElapsedTimer etimer;
    QhLoadingButton::SpinState spinState = QhLoadingButton::SpinClosed;
    int delayTime = 0;
    int minDisplayTime = 0;
    int spinTime = 200;
    bool bImageModeAtClose;

    int oldMinWidth;

public slots:
    void onTimeout();

private:
    QhLoadingButton *loading = nullptr;
};

#endif // QHLOADINGBUTTON_P_H
