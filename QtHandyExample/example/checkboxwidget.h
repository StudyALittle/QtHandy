#ifndef CHECKBOXWIDGET_H
#define CHECKBOXWIDGET_H

#include <QScrollArea>
#include <qhpage.h>

class CheckBoxWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    CheckBoxWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // CHECKBOXWIDGET_H
