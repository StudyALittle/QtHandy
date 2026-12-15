#include "qhstyleditemdelegate.h"
#include "qhstyleditemdelegate_p.h"
#include <QPainter>
#include <QApplication>
#include <QAbstractItemView>
#include <QToolTip>
#include <QHelpEvent>

QhStyledItemDelegate::QhStyledItemDelegate(QObject *parent) :
    QStyledItemDelegate(parent), d(new QhStyledItemDelegatePrivate)
{
}

QhStyledItemDelegate::~QhStyledItemDelegate()
{
}

int QhStyledItemDelegate::paddingLeft() const
{
    return d->paddingLeft;
}

QVector<int> QhStyledItemDelegate::paddingLeftColumns() const
{
    return d->paddingLeftColumns;
}

bool QhStyledItemDelegate::isToolTipCheck() const
{
    return d->bToolTipCheck;
}

void QhStyledItemDelegate::setPaddingLeft(int left)
{
    d->paddingLeft = left;
}

void QhStyledItemDelegate::setPaddingLeftColumns(const QVector<int> &columns)
{
    d->paddingLeftColumns = columns;
}

void QhStyledItemDelegate::setToolTipCheck(bool b)
{
    d->bToolTipCheck = b;
}

void QhStyledItemDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    if (d->paddingLeftColumns.contains(index.column())) {
        // 绘制样式
        {
            QStyleOptionViewItem opt = option;
            initStyleOption(&opt, index);
            opt.text.clear();

            const QWidget *widget = option.widget;
            QStyle *style = widget ? widget->style() : QApplication::style();
            style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);
        }

        // 绘制padding的文本
        {
            QStyleOptionViewItem opt = option;
            initStyleOption(&opt, index);
            opt.rect.adjust(d->paddingLeft, 0, 0, 0);

            const QWidget *widget = option.widget;
            QStyle *style = widget ? widget->style() : QApplication::style();
            style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);
        }
    } else {
        QStyledItemDelegate::paint(painter, option, index);
    }
}

bool QhStyledItemDelegate::helpEvent(
    QHelpEvent *event, QAbstractItemView *view, const QStyleOptionViewItem &option, const QModelIndex &index)
{
    if (d->bToolTipCheck) {
        QStyleOptionViewItem opt(option);
        initStyleOption(&opt, index);

        QRect textRect = view->style()->subElementRect(QStyle::SE_ItemViewItemText, &opt, view);
        if (d->paddingLeftColumns.contains(index.column()))
            textRect.adjust(d->paddingLeft, 0, 0, 0);

        QFontMetrics fm(opt.font);
        QString text = opt.text;
        bool truncated = fm.horizontalAdvance(text) > textRect.width();
        if (truncated) {
            QToolTip::showText(event->globalPos(), text, view, textRect);
        } else {
            QToolTip::hideText();
        }
    }
    return QStyledItemDelegate::helpEvent(event, view, option, index);
}

QhStyledItemDelegatePrivate::QhStyledItemDelegatePrivate()
{
}

QhStyledItemDelegatePrivate::~QhStyledItemDelegatePrivate()
{
}
