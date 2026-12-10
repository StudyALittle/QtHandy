#ifndef QHMESSAGEBOX_H
#define QHMESSAGEBOX_H

/**
 * @file       Qhmessagebox.h
 * @brief      Message prompt box
 *
 * @author     wmz
 * @date       2026/02/27
 * @history
 */

#include "qhbasepopup.h"
#include "QH_global.h"

class QhMessageBoxPrivate;

class QTHANDY_EXPORT QhMessageBox : public QhBasePopup
{
    Q_OBJECT

public:
    enum Icon {
        NoIcon,
        Question,
        Information,
        Warning,
        Critical,
    };

    QhMessageBox(QWidget *parent = nullptr);
    QhMessageBox(QWidget *contentWidget, QWidget *parent);
    ~QhMessageBox();

    static void setRoundedBorder(int borderRadius, int shadowWidth = 8);

    void setMessage(const QString &text);
    void setIcon(Icon icon);

    static Button question(QWidget *parent, const QString &title, const QString &text, Buttons buttons = ButtonOk);

    static Button information(QWidget *parent, const QString &title, const QString &text, Buttons buttons = ButtonOk);

    static Button warning(QWidget *parent, const QString &title, const QString &text, Buttons buttons = ButtonOk);

    static Button critical(QWidget *parent, const QString &title, const QString &text, Buttons buttons = ButtonOk);

    static Button message(
        Icon icon, QWidget *parent, const QString &title, const QString &text, Buttons buttons = ButtonAll);

protected:
    virtual void init();

private:
    QhMessageBoxPrivate *d;
    Q_DISABLE_COPY(QhMessageBox)
    friend class QhMessageBoxPrivate;
};

#endif // QHMESSAGEBOX_H
