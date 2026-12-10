#ifndef QHTEXTBROWSER_P_H
#define QHTEXTBROWSER_P_H

#include "qhdtwrapper.h"
#include "qhtextbrowser.h"

class QhTextBrowserPrivate : public QObject
{
    Q_OBJECT

public:
    QhTextBrowserPrivate();
    ~QhTextBrowserPrivate();

    Qt::Alignment textAlignment = Qt::AlignLeft | Qt::AlignTop;
    QhDTWrapper<qreal> topMargin;
    QhDTWrapper<qreal> leftMargin;
    QhDTWrapper<qreal> rightMargin;
};

#endif // QHTEXTBROWSER_P_H
