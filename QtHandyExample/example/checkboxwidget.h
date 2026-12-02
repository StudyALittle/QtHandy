#ifndef CHECKBOXWIDGET_H
#define CHECKBOXWIDGET_H

#include <qhpage.h>

class CheckBoxWidget : public QWidget, public QhPage
{
    Q_OBJECT

public:
    CheckBoxWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // CHECKBOXWIDGET_H
