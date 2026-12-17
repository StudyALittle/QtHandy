#ifndef QHCOMBOBOX_H
#define QHCOMBOBOX_H

#include <QComboBox>
#include "QH_global.h"

class QhComboBoxPrivate;

class QTHANDY_EXPORT QhComboBox : public QComboBox
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhComboBox)

public:
    QhComboBox(QWidget *parent = nullptr);
    QhComboBox(bool bModifyByWheel, QWidget *parent = nullptr);
    ~QhComboBox();

    /// @brief Can the values be switched using the mouse wheel(default false)
    bool isModifyByWheel() const;

    bool isClearable() const;

    void setModifyByWheel(bool b);

    /// @brief 设置可清空单选
    void setClearable(bool b);

    void clearItems();

protected:
    void wheelEvent(QWheelEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void leaveEvent(QEvent *e) override;

    bool cleardOptions(QMouseEvent *e);

    void clearStatus();
    void setClearStatus();

    /// @brief 是否存在选项
    virtual bool isExistOptions();
    /// @brief 清空存在选项
    virtual void clearOptions();
};

#endif // QHCOMBOBOX_H
