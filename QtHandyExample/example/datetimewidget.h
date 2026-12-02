#ifndef DATETIMEWIDGET_H
#define DATETIMEWIDGET_H

#include <qhpage.h>

class DateTimeWidget : public QWidget, public QhPage
{
    Q_OBJECT

public:
    DateTimeWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // DATETIMEWIDGET_H
