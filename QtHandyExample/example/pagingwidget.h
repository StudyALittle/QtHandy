#ifndef PAGINGWIDGET_H
#define PAGINGWIDGET_H

#include <qhpage.h>

class PagingWidget : public QWidget, public QhPage
{
    Q_OBJECT

public:
    PagingWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // PAGINGWIDGET_H
