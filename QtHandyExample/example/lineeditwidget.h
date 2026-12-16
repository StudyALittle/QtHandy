#ifndef LINEEDITWIDGET_H
#define LINEEDITWIDGET_H

#include <QScrollArea>
#include <qhpage.h>

class LineEditWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    LineEditWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // LINEEDITWIDGET_H
