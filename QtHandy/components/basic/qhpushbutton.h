#ifndef QHPUSHBUTTON_H
#define QHPUSHBUTTON_H

#include <QHBoxLayout>
#include <QPushButton>
#include <qhlabel.h>
#include "QH_global.h"

class QhPushButtonPrivate;

class QTHANDY_EXPORT QhPushButton : public QPushButton
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhPushButton)

    //    Q_PROPERTY_EX(int, TextOffset)

public:
    QhPushButton(QWidget *parent = nullptr);
    QhPushButton(const QString &text, QWidget *parent = nullptr);
    QhPushButton(QWidget *iconLeft, QWidget *iconRight, const QString &text, QWidget *parent = nullptr);
    ~QhPushButton();

    bool isImageMode() const;

    bool isIconLeftVisible() const;
    bool isIconRightVisible() const;
    bool isLabelTextVisible() const;

    /// @brief
    QString text() const;

    /// @brief
    QhLabel *textLabel() const;

    /// @brief
    QWidget *iconLeft() const;

    /// @brief
    QWidget *iconRight() const;

    QHBoxLayout *iconLayout();

    /// @brief
    void setImageMode(bool b);

    void setIconLeftVisible(bool visible);
    void setIconRightVisible(bool visible);
    void setLabelTextVisible(bool visible);

    /// @brief
    void setText(const QString &text);

    /// @brief
    void attachPropertyState(const QString &value);

protected:
    QSize sizeHint() const override;
    void paintEvent(QPaintEvent *e) override;
};

#endif // QHPUSHBUTTON_H
