#ifndef LABELWIDGET_H
#define LABELWIDGET_H

#include <QScrollArea>
#include <qhpage.h>

class LabelWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    LabelWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // LABELWIDGET_H
