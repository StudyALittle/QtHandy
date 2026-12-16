#ifndef PROGRESSBARWIDGET_H
#define PROGRESSBARWIDGET_H

#include <QScrollArea>
#include <qhpage.h>
#include <qhprogressbar.h>

class ProgressBarWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    ProgressBarWidget(QWidget *parent = nullptr);
};

#endif // PROGRESSBARWIDGET_H
