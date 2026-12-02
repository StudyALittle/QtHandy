#ifndef LINEEDITWIDGET_H
#define LINEEDITWIDGET_H

#include <qhpage.h>

class LineEditWidget : public QWidget, public QhPage
{
    Q_OBJECT

public:
    LineEditWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // LINEEDITWIDGET_H
