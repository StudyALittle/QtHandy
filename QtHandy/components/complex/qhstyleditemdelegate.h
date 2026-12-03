#ifndef QHSTYLEDITEMDELEGATE_H
#define QHSTYLEDITEMDELEGATE_H

#include <QStyledItemDelegate>
#include "QH_global.h"

class QhStyledItemDelegatePrivate;

class QTHANDY_EXPORT QhStyledItemDelegate : public QStyledItemDelegate
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhStyledItemDelegate)

public:
    QhStyledItemDelegate(QObject *parent = nullptr);
    ~QhStyledItemDelegate();

    int paddingLeft() const;
    QVector<int> paddingLeftColumns() const;
    bool isToolTipCheck() const;

    /// @brief 设置内边距（左侧）
    void setPaddingLeft(int left);

    /// @brief 设置内边距（左侧）所在的列
    void setPaddingLeftColumns(const QVector<int> &columns);

    /// @brief 设置是否检查未显示完整的文本tooltip提示，默认true
    void setToolTipCheck(bool b);

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    bool helpEvent(QHelpEvent *event, QAbstractItemView *view, const QStyleOptionViewItem &option,
        const QModelIndex &index) override;
};

#endif // QHSTYLEDITEMDELEGATE_H
