#ifndef BUTTONWIDGET_H
#define BUTTONWIDGET_H

#include <qhpage.h>

class ButtonWidget : public QWidget, public QhPage
{
    Q_OBJECT

public:
    ButtonWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // BUTTONWIDGET_H
