#ifndef QHHEADERVIEWFILTER_H
#define QHHEADERVIEWFILTER_H

#include <QWidget>
#include "qhheaderviewitem.h"
#include "QH_global.h"

class QhHeaderViewFilterPrivate;

class QTHANDY_EXPORT QhHeaderViewFilter: public QWidget
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhHeaderViewFilter)

public:
    /// QhHeaderViewItem::FilterType
    QhHeaderViewFilter(int ftype, QWidget *parent = nullptr);
    ~QhHeaderViewFilter();

    /// @brief 设置选项名称和数据（first: 显示名称，second: 显示对应的自定义数据）
    void setChoiceNames(const QVector<QPair<QString, QVariant> > &names);
    void updateChoiceNames(const QVector<QPair<QString, QVariant> > &names);

    /// @brief 设置选中的数据
    void setSelectedDatas(const QVector<QVariant> &datas);

    /// @brief 设置搜索框的PlaceholderText
    void setPlaceholderText(const QString &text);

    /// @brief 设置搜索文本
    void setSearchText(const QString &text);

    /// @brief 过滤类型 QhHeaderViewItem::FilterType
    int fType() const;

    /// @brief 搜索文本
    QString searchText() const;

    /// @brief 选中的数据
    QVector<QVariant> selectedDatas() const;

signals:
    /// @brief 过滤完成, bFilter(false: 取消过滤；true: 过滤)
    void filterFinished(bool bFilter);
};

#endif // QHHEADERVIEWFILTER_H
