#ifndef TEXTEDITWIDGET_H
#define TEXTEDITWIDGET_H

#include <QScrollArea>
#include <qhpage.h>

class TextEditWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    TextEditWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

#endif // TEXTEDITWIDGET_H
