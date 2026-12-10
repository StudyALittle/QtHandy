#ifndef QHFLOWLAYOUT_H
#define QHFLOWLAYOUT_H

/**
 * @file       qhflowlayout.h
 * @brief      流式布局
 *
 * @author     wmz
 * @date       2026/12/09
 * @history
 */

#include <QLayout>
#include <QStyle>
#include "QH_global.h"

class QhFlowLayoutPrivate;

class QTHANDY_EXPORT QhFlowLayout : public QLayout
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhFlowLayout)

public:
    enum FlowType {
        Flow_Default,           // 默认宽度
        Flow_EqualDistribution, // 均分宽度（每个item的宽度一致）
    };

    QhFlowLayout(QWidget *parent = nullptr);
    QhFlowLayout(FlowType flowType, QWidget *parent = nullptr);
    ~QhFlowLayout();

    void setFlowType(FlowType flowType);
    void setHorizontalSpacing(int space);
    void setVerticalSpacing(int space);

    FlowType flowType() const;
    int horizontalSpacing() const;
    int verticalSpacing() const;

    /// @brief 拓展方向
    Qt::Orientations expandingDirections() const override;

    /// @brief 高度是否随宽度重新计算
    bool hasHeightForWidth() const override;

    /// @brief 根据宽度计算高度
    int heightForWidth(int width) const override;

    /// @brief 添加item
    void addItem(QLayoutItem *item) override;

    /// @brief 返回items数量
    int count() const override;

    /// @brief 返回索引位置的item
    QLayoutItem *itemAt(int index) const override;

    /// @brief 取出索引位置的item
    QLayoutItem *takeAt(int index) override;

    /// @brief 最小大小
    QSize minimumSize() const override;

    /// @brief 建议大小
    QSize sizeHint() const override;

    /// @brief 设置布局位置大小
    void setGeometry(const QRect &rect) override;

private:
    /// @brief 布局计算
    /// @param rect: 布局内容区域
    /// @param testOnly: true，只计算高度，false，参与布局
    /// @return 返回布局后的高度
    int doLayout(const QRect &rect, bool testOnly) const;

    /// @brief 建议间距
    int smartSpacing(QStyle::PixelMetric pm) const;
};

#endif // QHFLOWLAYOUT_H
