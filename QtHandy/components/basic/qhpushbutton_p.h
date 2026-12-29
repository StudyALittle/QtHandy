#ifndef QHPUSHBUTTON_P_H
#define QHPUSHBUTTON_P_H

#include <QMap>
#include <QLabel>
#include "qhpushbutton.h"
#include "qhstyle.h"

class QhPushButtonPrivate : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(QhPushButtonPrivate)

public:
    QhPushButtonPrivate(QhPushButton *p);

    QString text;
    QString attachState;

    bool bImageMode = false;
    QHBoxLayout *layout = nullptr;
    QWidget *iconLeft = nullptr;
    QhLabel *labelText = nullptr;
    QWidget *iconRight = nullptr;
    bool bIconLeftVisible = true;
    bool bIconRightVisible = true;
    bool bLabelTextVisible = true;

    void init(QWidget *labelIconLeft, QWidget *labelIconRight);
    QhStyle::PseudoState currentState(QStyleOptionButton &option);

private:
    QhPushButton *p = nullptr;
};

#endif // QHPUSHBUTTON_P_H
