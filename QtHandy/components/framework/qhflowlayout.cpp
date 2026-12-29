#include "qhflowlayout.h"
#include "qhflowlayout_p.h"
#include <QStyle>
#include <QWidget>
#include <QDebug>

QhFlowLayout::QhFlowLayout(QWidget *parent) : QLayout(parent), d(new QhFlowLayoutPrivate)
{
}

QhFlowLayout::QhFlowLayout(FlowType flowType, QWidget *parent) : QLayout(parent), d(new QhFlowLayoutPrivate)
{
    setFlowType(flowType);
}

QhFlowLayout::~QhFlowLayout()
{
    while (d->items.size() > 0) {
        delete d->items.takeAt(0);
    }
}

void QhFlowLayout::setFlowType(FlowType flowType)
{
    d->flowType = flowType;
}

void QhFlowLayout::setHorizontalSpacing(int space)
{
    d->hSpace = space;
}

void QhFlowLayout::setVerticalSpacing(int space)
{
    d->vSpace = space;
}

QhFlowLayout::FlowType QhFlowLayout::flowType() const
{
    return d->flowType;
}

int QhFlowLayout::horizontalSpacing() const
{
    return (d->hSpace >= 0) ? d->hSpace : smartSpacing(QStyle::PM_LayoutHorizontalSpacing);
}

int QhFlowLayout::verticalSpacing() const
{
    return (d->vSpace >= 0) ? d->vSpace : smartSpacing(QStyle::PM_LayoutVerticalSpacing);
}

Qt::Orientations QhFlowLayout::expandingDirections() const
{
    return Qt::Horizontal;
}

bool QhFlowLayout::hasHeightForWidth() const
{
    return true;
}

int QhFlowLayout::heightForWidth(int width) const
{
    return doLayout(QRect(0, 0, width, 0), true);
}

void QhFlowLayout::addItem(QLayoutItem *item)
{
    d->items.append(item);
}

int QhFlowLayout::count() const
{
    return d->items.size();
}

QLayoutItem *QhFlowLayout::itemAt(int index) const
{
    return d->items.value(index);
}

QLayoutItem *QhFlowLayout::takeAt(int index)
{
    return (index < 0 || index >= d->items.size()) ? nullptr : d->items.takeAt(index);
}

QSize QhFlowLayout::minimumSize() const
{
    QSize size;
    for (auto &item : d->items) {
        size = size.expandedTo(item->minimumSize());
    }
#if 0
    size += QSize(2 * margin(), 2 * margin());
    return size;
#else
    QMargins margins = contentsMargins();
    size += QSize(margins.left() + margins.right(), margins.top() + margins.bottom());
    return size;
#endif
}

QSize QhFlowLayout::sizeHint() const
{
    return minimumSize();
}

void QhFlowLayout::setGeometry(const QRect &rect)
{
    QLayout::setGeometry(rect);
    doLayout(rect, false);
}

int QhFlowLayout::doLayout(const QRect &rect, bool testOnly) const
{
    QMargins mgs = this->contentsMargins();

    QRect effectiveRect = rect.adjusted(mgs.left(), mgs.top(), -mgs.right(), -mgs.bottom());
    int x = effectiveRect.x();
    int y = effectiveRect.y();

    int hSpacing = horizontalSpacing();
    int vSpacing = verticalSpacing();

    int suggestedWidth = 0;
    int suggestedHeight = 0;
    int columnCount = 0;
    if (d->flowType == Flow_EqualDistribution) {
        for (auto &item : d->items) {
            auto size = item->sizeHint();
            int minWidth = item->minimumSize().width();
            int minHeight = item->minimumSize().height();
            if (qMax(minWidth, size.width()) > suggestedWidth)
                suggestedWidth = size.width();
            if (qMax(minHeight, size.height()) > suggestedHeight)
                suggestedHeight = size.height();
        }

        if (effectiveRect.size().width() <= 0 || suggestedWidth <= 0) {
            columnCount = 1;
        } else {
            columnCount = effectiveRect.size().width() / suggestedWidth;
            if (columnCount <= 0) {
                columnCount = 1;
            } else if ((columnCount * suggestedWidth + (columnCount - 1) * hSpacing > effectiveRect.size().width()) &&
                       columnCount > 1) {
                columnCount--;
            }
            suggestedWidth = (effectiveRect.size().width() - (columnCount - 1) * hSpacing) / columnCount;
        }
        // qDebug() << "Ly-CC: " << columnCount;
    }

    for (int i = 0; i < d->items.size(); ++i) {
        const auto &item = d->items.at(i);
        if (d->flowType == Flow_EqualDistribution) {
            if (i > 0 && i % columnCount == 0) {
                y += suggestedHeight;
                y += vSpacing;
                x = effectiveRect.x();
            }

            if (!testOnly)
                item->setGeometry(QRect(QPoint(x, y), QSize(suggestedWidth, suggestedHeight)));
            x += suggestedWidth;
            x += hSpacing;
        } else {
            int nextX = x + item->sizeHint().width() + hSpacing;
            if (nextX - hSpacing > effectiveRect.right() && suggestedHeight > 0) {
                x = effectiveRect.x();
                y = y + suggestedHeight + vSpacing;
                nextX = x + item->sizeHint().width() + hSpacing;
                suggestedHeight = 0;
            }

            if (!testOnly)
                item->setGeometry(QRect(QPoint(x, y), item->sizeHint()));

            x = nextX;
            suggestedHeight = qMax(suggestedHeight, item->sizeHint().height());
        }
    }
    return y + suggestedHeight + mgs.bottom() - rect.y();
}

int QhFlowLayout::smartSpacing(QStyle::PixelMetric pm) const
{
    QObject *parent = this->parent();
    if (!parent) {
        return 0;
    } else if (parent->isWidgetType()) {
        QWidget *pw = static_cast<QWidget *>(parent);
        return pw->style()->pixelMetric(pm, nullptr, pw);
    } else {
        return static_cast<QLayout *>(parent)->spacing();
    }
}

QhFlowLayoutPrivate::QhFlowLayoutPrivate()
{
}

QhFlowLayoutPrivate::~QhFlowLayoutPrivate()
{
}
