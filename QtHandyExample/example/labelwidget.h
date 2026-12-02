#ifndef LABELWIDGET_H
#define LABELWIDGET_H

#include <qhpage.h>

class LabelWidget : public QWidget, public QhPage
{
    Q_OBJECT

public:
    LabelWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // LABELWIDGET_H
