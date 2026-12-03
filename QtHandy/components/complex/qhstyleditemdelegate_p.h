#ifndef QHSTYLEDITEMDELEGATE_P_H
#define QHSTYLEDITEMDELEGATE_P_H

#include "qhstyleditemdelegate.h"

class QhStyledItemDelegatePrivate : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(QhStyledItemDelegatePrivate)

public:
    QhStyledItemDelegatePrivate();
    ~QhStyledItemDelegatePrivate();

    int paddingLeft = 0;
    QVector<int> paddingLeftColumns;

    bool bToolTipCheck = true;
};

#endif // QHSTYLEDITEMDELEGATE_P_H
