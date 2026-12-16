#ifndef POPUPWIDGET_H
#define POPUPWIDGET_H

#include <QScrollArea>
#include <qhpage.h>
#include <qhbasepopup.h>
#include <qhbasepopupcontent.h>

class PopupWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    PopupWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;
};

class PopupWay1 : public QhBasePopup
{
    Q_OBJECT

public:
    PopupWay1(const QString &title, QWidget *parent = nullptr);

protected:
    bool afterButtonOk() override;
    bool afterButtonCancel() override;
    bool afterButtonClose() override;
};

class PopupWay2 : public QhBasePopupContent
{
    Q_OBJECT

public:
    PopupWay2(QWidget *parent = nullptr);
    ~PopupWay2();

    static bool exec(const QString &title);

protected:
    bool afterButtonOk() override;
    bool afterButtonCancel() override;
    bool afterButtonClose() override;
};

#endif // POPUPWIDGET_H
