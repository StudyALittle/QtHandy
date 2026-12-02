#ifndef QHTABLEWIDGET_P_H
#define QHTABLEWIDGET_P_H

#include <QAbstractItemView>
#include <QGraphicsDropShadowEffect>
#include "qhtablewidget.h"
#include "qhtablewidgetitem.h"

class QhTableWidgetPrivate : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(QhTableWidgetPrivate)

public:
    QhTableWidgetPrivate(QhTableWidget *tbw);
    ~QhTableWidgetPrivate();

    void init();
    void initFrozenTable();
    void initFrozenTable(QhTableWidget **tb, int columnCount);
    void updateItemSize();
    void updateFrozenTableGeometry(int behindWidth = -1);
    int columnToFrozenBehind(int column);
    int columnFromFrozenBehind(int column);

    bool eventFilter(QObject *obj, QEvent *event) override;
    void updateOverlapFrozenTable();

    QhTableWidget *tableWidget;
    QhHeaderView *hHeaderView;
    QList<QhTableWidgetItem *> hItems;
    bool bFrozenTable = false;

    // 用于优化表格宽度显示
    bool bExceedAverageAdd = false;

    // 冻结前面的表格（一般用于复选框选择）
    bool bInitFrozenTableFront = false;
    QhTableWidget *frozenTableFront = nullptr;
    // QhHeaderView *hHeaderViewFront = nullptr;
    // 冻结后面的表格（一般用于放置操作按钮）
    bool bInitFrozenTableBehind = false;
    QhTableWidget *frozenTableBehind = nullptr;
    // QhHeaderView *hHeaderViewBehind = nullptr;

    // 前后冻结表格有滚动表格时，重叠未重叠（用于设置阴影）
    bool bOverlapInitFirst = true;
    bool bOverlapFrozenTableFront = false;
    bool bOverlapFrozenTableBehind = false;
    std::function<void(QTableWidget *, bool)> funcOverlapFrozenTableFront = nullptr;
    std::function<void(QTableWidget *, bool)> funcOverlapFrozenTableBehind = nullptr;
};

class QTHANDY_EXPORT QhTableWidgetItemPrivate
{
public:
    QhTableWidgetItemPrivate()
    {
    }
    ~QhTableWidgetItemPrivate()
    {
    }

    int index;                         // 索引
    QString name;                      // 项名称
    int size = 50;                     // 大小
    bool bFillRemainSize = false;      // 补齐剩余的大小，只有一个有效
    QTableWidgetItem *item = nullptr;  // qt item
    QhHeaderViewItem *hitem = nullptr; // 表头自定义item
    QVariant customData;               //
};

#endif // QHTABLEWIDGET_P_H
