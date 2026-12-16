#ifndef DATETIMEWIDGET_H
#define DATETIMEWIDGET_H

#include <QScrollArea>
#include <qhpage.h>

class DateTimeWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    DateTimeWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // DATETIMEWIDGET_H
