#ifndef QHHEADERVIEWITEM_H
#define QHHEADERVIEWITEM_H

#include <QWidget>
#include <QCheckBox>
#include <QLabel>
#include <QHBoxLayout>
#include <QPushButton>
#include "qhtablewidget.h"
#include "QH_global.h"

class QhHeaderViewFilter;
class QhHeaderViewItemPrivate;

class QTHANDY_EXPORT QhHeaderViewItem : public QWidget
{
    Q_OBJECT
    friend class QhHeaderView;
    friend class QhTableWidget;
    Q_PRIVATE_VARIABLE(QhHeaderViewItem)

public:
    /// ly, labelName, buttonOrder, buttonFilter
    typedef std::function<void(QHBoxLayout *, QLabel *, QPushButton *, QPushButton *)> CB_LayoutContent;

    /// @biref 窗口类型
    enum WType {
        WT_CheckBox,     // 复选框
        WT_Filter,       // 过滤筛选（FilterType）
        WT_Custom = 100, // 自定义
    };

    /// @brief 过滤类型
    enum FilterType {
        FT_Text,    // 文本搜索
        FT_MChoice, // 多选
        FT_SChoice, // 单选
        FT_Custom,  // 自定义
    };

    /// @brief 排序
    enum SortOrder {
        Order_Not, // 不排序
        Order_Asc, // 升序
        Order_Desc // 降序
    };

    /// @brief 构造函数
    /// @param wtype: 窗口类型
    QhHeaderViewItem(int wtype, CB_LayoutContent layoutWidgetCB = nullptr, QWidget *parent = nullptr);
    QhHeaderViewItem(int filterType, const QVector<QPair<QString, QVariant> > &choiceNames,
        CB_LayoutContent layoutWidgetCB = nullptr, QWidget *parent = nullptr);
    ~QhHeaderViewItem();

    /// @brief 设置项名称
    void setName(const QString &name);

    /// @brief 设置是否显示筛选
    void setFilterVisible(bool b);

    /// @brief 设置是否筛选状态
    void setFilter(bool b);

    /// @brief 设置列筛选是否启用
    void setColumnFilterEnabled(bool b);

    /// @brief 设置排序是否启用
    void setSortOrderVisible(bool b);

    /// @brief 设置排序
    void setSortOrder(SortOrder sortOrder);

    /// @brief 设置过滤类型 FilterType
    void setFilterType(int filterType);

    /// @brief 设置选项名称和数据（first: 显示名称，second: 显示对应的自定义数据）
    void setChoiceNames(const QVector<QPair<QString, QVariant> > &names);

    /// @brief 设置选中的数据
    void setSelectedDatas(const QVector<QVariant> &datas);

    /// @brief 设置搜索框的PlaceholderText
    void setPlaceholderText(const QString &text);

    /// @brief 设置搜索文本
    void setSearchText(const QString &text);

    /// @brief 设置排序按钮大小
    void setOrderButtonSize(const QSize &size);

    /// @brief 设置过滤按钮大小
    void setFilterButtonSize(const QSize &size);

    /// @brief 复选框
    QCheckBox *checkBox();

    /// @brief 项名称
    QString name() const;

    /// @brief 窗口类型
    int widgetType() const;

    /// @brief
    bool isFilterVisible(bool b);

    /// @brief 是否筛选状态
    bool isFilter() const;

    /// @brief 列筛选是否启用
    bool isColumnFilterEnabled() const;

    /// @brief 是否开启排序
    bool isSortOrderVisible() const;

    /// @brief 排序
    SortOrder sortOrder() const;

    /// @brief 过滤类型(FilterType)
    int filterType() const;

    /// @brief 选择名称
    QVector<QPair<QString, QVariant> > choiceNames() const;

    /// @brief 选中的数据
    QVector<QVariant> selectedDatas() const;

    /// @brief 搜索框的PlaceholderText
    QString placeholderText() const;

    /// @brief 搜索文本
    QString searchText() const;

    QhTableWidget *tableWidget() const;

    static QhHeaderViewItem *createCheckBox();
    static QhHeaderViewItem *createLabel(
        const QString &name, Qt::Alignment align = Qt::AlignCenter, const QMargins &mgs = QMargins(0, 0, 0, 0));
    static QhHeaderViewItem *createItem(bool bOrder, bool bFilter, const QString &placeText,
        QhHeaderViewItem::FilterType fType, const QVector<QPair<QString, QVariant> > &datas = {},
        CB_LayoutContent layoutWidgetCB = nullptr, const QSize btnSize = QSize(20, 20));
    static QhHeaderViewItem *createOrder(
        CB_LayoutContent layoutWidgetCB = nullptr, const QSize btnSize = QSize(20, 20));
    static QhHeaderViewItem *createFilterText(
        const QString &placeText, CB_LayoutContent layoutWidgetCB = nullptr, const QSize btnSize = QSize(20, 20));
    static QhHeaderViewItem *createFilterMChoice(const QVector<QPair<QString, QVariant> > &datas,
        CB_LayoutContent layoutWidgetCB = nullptr, const QSize btnSize = QSize(20, 20));
    static QhHeaderViewItem *createFilterSChoice(const QVector<QPair<QString, QVariant> > &datas,
        CB_LayoutContent layoutWidgetCB = nullptr, const QSize btnSize = QSize(20, 20));
    static QhHeaderViewItem *createOrderFilterText(
        const QString &placeText, CB_LayoutContent layoutWidgetCB = nullptr, const QSize btnSize = QSize(20, 20));
    static QhHeaderViewItem *createOrderFilterMChoice(const QVector<QPair<QString, QVariant> > &datas,
        CB_LayoutContent layoutWidgetCB = nullptr, const QSize btnSize = QSize(20, 20));
    static QhHeaderViewItem *createOrderFilterSChoice(const QVector<QPair<QString, QVariant> > &datas,
        CB_LayoutContent layoutWidgetCB = nullptr, const QSize btnSize = QSize(20, 20));

signals:
    /// @brief 选中状态变化（WT_CheckBox有效）
    /// @param index: 对应表头的行/列索引
    void checkStateChanged(int index, int state);

    /// @brief 排序状态变化
    void sortOrderChanged(int index, int sortOrder);

    /// @brief 过滤完成, bFilter(false: 取消过滤；true: 过滤)
    void filterFinished(int index, bool bFilter);

protected:
    void setIndex(int index);
    void setTableWidget(QhTableWidget *tableWidget);

    /// FilterType
    virtual QhHeaderViewFilter *createViewFilter(int ftype);
};

#endif // QHHEADERVIEWITEM_H
