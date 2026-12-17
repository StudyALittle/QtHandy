#ifndef QHMCOMBOBOX_H
#define QHMCOMBOBOX_H

/**
 * @file       qhmcombobox.h
 * @brief      多选下拉框
 *
 * @author     wmz
 * @date       2026/06/30
 * @history
 */

#include <QEvent>
#include "qhcombobox.h"
#include "QH_global.h"

class QhMComboBoxPrivate;

class QTHANDY_EXPORT QhMComboBox : public QhComboBox
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhMComboBox)
    Q_PROPERTY_EX(int, FirstItemHeight)

public:
    QhMComboBox(QWidget *parent = nullptr);
    ~QhMComboBox();

    void addItem(const QString &text, const QVariant &userData = QVariant());
    void addItems(const QStringList &texts);

    void setSelects(const QStringList &texts);

    QStringList selectTexts() const;
    QList<QVariant> selectDatas() const;

    int getFirstItemHeight() const;
    void setFirstItemHeight(int height);

    void hidePopup() override;
    void showPopup() override;

protected:
    bool isExistOptions() override;
    void clearOptions() override;

    void mousePressEvent(QMouseEvent *e) override;
    bool testShowPopup(QEvent::Type type, const QPoint &pos);
};

#endif // QHMCOMBOBOX_H
