#ifndef COMBOBOXWIDGET_H
#define COMBOBOXWIDGET_H

#include <QScrollArea>
#include <qhpage.h>

class ComboBoxWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    ComboBoxWidget(QWidget *parent = nullptr);
};

#endif // COMBOBOXWIDGET_H
