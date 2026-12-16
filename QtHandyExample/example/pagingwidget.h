#ifndef PAGINGWIDGET_H
#define PAGINGWIDGET_H

#include <QScrollArea>
#include <qhpage.h>

class PagingWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    PagingWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // PAGINGWIDGET_H
