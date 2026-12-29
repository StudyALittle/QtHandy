#include "qhtablewidget.h"
#include "qhtablewidget_p.h"
#include <QResizeEvent>
#include <QHeaderView>
#include <QScrollBar>
#include "qhheaderview.h"
#include "qhheaderviewitem.h"

#define FROZEN_FRONT_BEHIND(DoFront, DoBehind)              \
    if (d->frozenTableFront) {                              \
        int colCnt = d->frozenTableFront->columnCount();    \
        if (column < colCnt) {                              \
            DoFront;                                        \
        }                                                   \
    }                                                       \
    if (d->frozenTableBehind) {                             \
        int behindColumn = d->columnToFrozenBehind(column); \
        if (behindColumn >= 0) {                            \
            DoBehind;                                       \
        }                                                   \
    }

QhTableWidget::QhTableWidget(QWidget *parent) : QTableWidget(parent), d(new QhTableWidgetPrivate(this))
{
    d->init();
}

QhTableWidget::QhTableWidget(int rows, int columns, QWidget *parent) :
    QTableWidget(rows, columns, parent), d(new QhTableWidgetPrivate(this))
{
    d->init();
}

QhTableWidget::~QhTableWidget()
{
    this->clearContents();
    if (!d->bFrozenTable)
        for (auto &item : d->hItems) delete item;
    d->hItems.clear();
}

QTableWidget *QhTableWidget::frozenTableFront() const
{
    return d->frozenTableFront;
}

QhHeaderView *QhTableWidget::hHeaderViewFront() const
{
    return d->frozenTableFront ? d->frozenTableFront->hHeaderView() : nullptr;
}

QTableWidget *QhTableWidget::frozenTableBehind() const
{
    return d->frozenTableBehind;
}

QhHeaderView *QhTableWidget::hHeaderViewBehind() const
{
    return d->frozenTableBehind ? d->frozenTableBehind->hHeaderView() : nullptr;
}

QhHeaderView *QhTableWidget::hHeaderView() const
{
    return d->hHeaderView;
}

QList<QhTableWidgetItem *> QhTableWidget::horizontalHeaderItems() const
{
    return d->hItems;
}

void QhTableWidget::setFuncOverlapFrozenTableFront(const std::function<void(QTableWidget *, bool)> &func)
{
    d->funcOverlapFrozenTableFront = func;
}

void QhTableWidget::setFuncOverlapFrozenTableBehind(const std::function<void(QTableWidget *, bool)> &func)
{
    d->funcOverlapFrozenTableBehind = func;
}

void QhTableWidget::openFrozenTableFront(int columnCount)
{
    d->initFrozenTable(&(d->frozenTableFront), columnCount);
    d->initFrozenTable();
    d->frozenTableFront->setObjectName("FrozenTableFront");
}

void QhTableWidget::openFrozenTableBehind(int columnCount)
{
    d->initFrozenTable(&(d->frozenTableBehind), columnCount);
    d->initFrozenTable();
    d->frozenTableBehind->setObjectName("FrozenTableBehind");

    // d->frozenTableBehind->setStyleSheet("border: 1px solid red;");
}

QhHeaderViewItem *QhTableWidget::horizontalHeaderItemAt(int column)
{
    FROZEN_FRONT_BEHIND(                                                 //
        return d->frozenTableFront->hHeaderView()->itemAt(column),       //
        return d->frozenTableBehind->hHeaderView()->itemAt(behindColumn) //
    )
    return d->hHeaderView->itemAt(column);
}

void QhTableWidget::setHorizontalHeaderItems(const QList<QhTableWidgetItem *> &items, bool bExceedAverageAdd)
{
    d->bExceedAverageAdd = bExceedAverageAdd;
    d->hItems = items;

    this->setColumnCount(items.size());
    QStringList labels;
    for (int column = 0; column < items.size(); ++column) {
        auto &item = items[column];
        labels.append(item->hitem() ? QString() : item->name());
    }

    if (d->frozenTableFront) {
        QStringList frontLabels;
        QList<QhTableWidgetItem *> itemFronts;
        for (int n = 0; n < labels.size() && n < d->frozenTableFront->columnCount(); ++n) {
            frontLabels.append(labels.at(n));
            labels[n].clear();
            itemFronts.append(items[n]);
        }
        d->frozenTableFront->setHorizontalHeaderLabels(frontLabels);
        d->frozenTableFront->setHorizontalHeaderItems(itemFronts);
    }
    if (d->frozenTableBehind) {
        QStringList behindLabels;
        QList<QhTableWidgetItem *> itemBehinds;
        for (int n = labels.size() - 1, cnt = 0; n >= 0 && cnt < d->frozenTableBehind->columnCount(); --n, ++cnt) {
            behindLabels.insert(0, labels.at(n));
            labels[n].clear();
            itemBehinds.insert(0, items[n]);
        }
        d->frozenTableBehind->setHorizontalHeaderLabels(behindLabels);
        d->frozenTableBehind->setHorizontalHeaderItems(itemBehinds);
    }

    this->setHorizontalHeaderLabels(labels);

    for (int column = 0; column < items.size(); ++column) {
        auto &item = items[column];
        if (item->item()) {
            this->setHorizontalHeaderItem(column, item->item());
        }

        if (item->hitem()) {
            item->hitem()->setName(item->name());
            item->hitem()->setTableWidget(this);
            connect(item->hitem(), &QhHeaderViewItem::sortOrderChanged, this, &QhTableWidget::sortOrderChanged);
            connect(item->hitem(), &QhHeaderViewItem::filterFinished, this, &QhTableWidget::filterFinished);
#if 0
            if (d->frozenTableFront) {
                int colCnt = d->frozenTableFront->columnCount();
                if (column < colCnt) {
                    d->frozenTableFront->setItem(column, item->hitem());
                    continue;
                }
            }

            if (d->hHeaderViewBehind) {
                int behindCol = d->columnToFrozenBehind(column);
                if (behindCol >= 0) {
                    d->hHeaderViewBehind->setItem(behindCol, item->hitem());
                    continue;
                }
            }
#endif
            if (d->frozenTableFront) {
                int colCnt = d->frozenTableFront->columnCount();
                if (column < colCnt) {
                    continue;
                }
            }
            if (d->frozenTableBehind) {
                int behindCol = d->columnToFrozenBehind(column);
                if (behindCol >= 0) {
                    continue;
                }
            }
            d->hHeaderView->setItem(column, item->hitem());
        }
    }

    d->updateItemSize();
    d->updateFrozenTableGeometry();
}

void QhTableWidget::setRowCount(int count)
{
    if (d->frozenTableFront)
        d->frozenTableFront->setRowCount(count);
    if (d->frozenTableBehind)
        d->frozenTableBehind->setRowCount(count);
    QTableWidget::setRowCount(count);
}

void QhTableWidget::setItem(int row, int column, QTableWidgetItem *item)
{
    FROZEN_FRONT_BEHIND(                                              //
        return d->frozenTableFront->setItem(row, column, item),       //
        return d->frozenTableBehind->setItem(row, behindColumn, item) //
    )
    QTableWidget::setItem(row, column, item);
}

QTableWidgetItem *QhTableWidget::setCellText(int row, int column, const QString &text, int alignment)
{
    auto *item = new QTableWidgetItem(text);
    item->setTextAlignment(alignment);
    setItem(row, column, item);
    return item;
}

void QhTableWidget::setCellWidget(int row, int column, QWidget *widget)
{
    FROZEN_FRONT_BEHIND(                                                      //
        return d->frozenTableFront->setCellWidget(row, column, widget),       //
        return d->frozenTableBehind->setCellWidget(row, behindColumn, widget) //
    )
    QTableWidget::setCellWidget(row, column, widget);
}

void QhTableWidget::setColumnWidth(int column, int width)
{
    FROZEN_FRONT_BEHIND(                                          //
        d->frozenTableFront->setColumnWidth(column, width),       //
        d->frozenTableBehind->setColumnWidth(behindColumn, width) //
    )
    QTableWidget::setColumnWidth(column, width);
}

void QhTableWidget::setGridStyle(Qt::PenStyle style)
{
    QTableWidget::setGridStyle(style);
    if (d->frozenTableFront)
        d->frozenTableFront->setGridStyle(style);
    if (d->frozenTableBehind)
        d->frozenTableBehind->setGridStyle(style);
}

void QhTableWidget::setEditTriggers(EditTriggers triggers)
{
    QTableWidget::setEditTriggers(triggers);
    if (d->frozenTableFront)
        d->frozenTableFront->setEditTriggers(triggers);
    if (d->frozenTableBehind)
        d->frozenTableBehind->setEditTriggers(triggers);
}

void QhTableWidget::setSelectionMode(SelectionMode mode)
{
    QTableWidget::setSelectionMode(mode);
    if (d->frozenTableFront)
        d->frozenTableFront->setSelectionMode(mode);
    if (d->frozenTableBehind)
        d->frozenTableBehind->setSelectionMode(mode);
}

void QhTableWidget::setColumnHidden(int column, bool hide)
{
    QTableWidget::setColumnHidden(column, hide);
    if (column < d->hItems.size()) {
        auto *item = d->hItems.at(column);
        if (item->hitem())
            item->hitem()->setVisible(!hide);
    }
}

QTableWidgetItem *QhTableWidget::item(int row, int column) const
{
    FROZEN_FRONT_BEHIND(                                     //
        return d->frozenTableFront->item(row, column),       //
        return d->frozenTableBehind->item(row, behindColumn) //
    )
    return QTableWidget::item(row, column);
}

QWidget *QhTableWidget::cellWidget(int row, int column) const
{
    FROZEN_FRONT_BEHIND(                                           //
        return d->frozenTableFront->cellWidget(row, column),       //
        return d->frozenTableBehind->cellWidget(row, behindColumn) //
    )
    return QTableWidget::cellWidget(row, column);
}

void QhTableWidget::clearContents()
{
    if (d->frozenTableFront)
        d->frozenTableFront->clearContents();
    if (d->frozenTableBehind)
        d->frozenTableBehind->clearContents();
    QTableWidget::clearContents();
}

void QhTableWidget::clear()
{
    if (d->frozenTableFront)
        d->frozenTableFront->clear();
    if (d->frozenTableBehind)
        d->frozenTableBehind->clear();
    QTableWidget::clear();
}

void QhTableWidget::horizontalHeaderAssociatedCheckBoxStatus(int column)
{
    auto *hHeaderItem = this->horizontalHeaderItemAt(column);
    // 表头第一行复选框为选中状态跟表格数据复选框状态同步
    connect(hHeaderItem, &QhHeaderViewItem::checkStateChanged, this, [this, column](int /*index*/, int state) {
        auto *hHeaderItem = this->horizontalHeaderItemAt(column);
        if (state == Qt::PartiallyChecked)
            return;

        hHeaderItem->checkBox()->setTristate(false);
        int rowCount = this->rowCount();
        for (int row = 0; row < rowCount; ++row) {
            auto *w = static_cast<QhHeaderViewItem *>(this->cellWidget(row, column));
            if (!w || !w->inherits("QhHeaderViewItem"))
                continue;

            w->checkBox()->blockSignals(true);
            w->checkBox()->setCheckState((Qt::CheckState)state);
            w->checkBox()->blockSignals(false);
        }
    });
}

void QhTableWidget::associatedHorizontalHeaderCheckBoxStatus(QhHeaderViewItem *item, int column)
{
    connect(item, &QhHeaderViewItem::checkStateChanged, this, [this, column](int /*index*/, int state) {
        auto *hHeaderItem = horizontalHeaderItemAt(column);
        if (!hHeaderItem || state == Qt::PartiallyChecked)
            return;

        int rowCount = this->rowCount();
        QList<int> rows = this->checkedRows<QhHeaderViewItem>(column);
        hHeaderItem->blockSignals(true);
        if (rows.isEmpty()) {
            hHeaderItem->checkBox()->setTristate(false);
            hHeaderItem->checkBox()->setCheckState(Qt::Unchecked);
        } else if (rows.size() == rowCount) {
            hHeaderItem->checkBox()->setTristate(false);
            hHeaderItem->checkBox()->setCheckState(Qt::Checked);
        } else {
            hHeaderItem->checkBox()->setTristate(true);
            hHeaderItem->checkBox()->setCheckState(Qt::PartiallyChecked);
        }
        hHeaderItem->blockSignals(false);
    });
}

void QhTableWidget::setHorizontalHeaderCheckBoxState(Qt::CheckState state, int column)
{
    auto *hHeaderItem = this->horizontalHeaderItemAt(column);
    if (hHeaderItem && hHeaderItem->checkBox())
        hHeaderItem->checkBox()->setCheckState(state);
}

void QhTableWidget::updateColunmWidth()
{
    d->updateItemSize();
}

void QhTableWidget::resizeEvent(QResizeEvent *e)
{
    QTableWidget::resizeEvent(e);

    if (d->bFrozenTable)
        return;

    d->updateItemSize();
    d->updateFrozenTableGeometry();
}

QModelIndex QhTableWidget::moveCursor(CursorAction cursorAction, Qt::KeyboardModifiers modifiers)
{
    if (d->bFrozenTable)
        return QTableWidget::moveCursor(cursorAction, modifiers);

    QModelIndex current = QTableView::moveCursor(cursorAction, modifiers);

    if (d->frozenTableFront && cursorAction == MoveLeft && current.column() > 0 &&
        visualRect(current).topLeft().x() < d->frozenTableFront->columnWidth(0)) {
        const int newValue = this->horizontalScrollBar()->value() + visualRect(current).topLeft().x() -
                             d->frozenTableFront->columnWidth(0);
        this->horizontalScrollBar()->setValue(newValue);
    }
    if (d->frozenTableBehind && cursorAction == MoveLeft && current.column() > 0 &&
        visualRect(current).topLeft().x() < d->frozenTableBehind->columnWidth(0)) {
        const int newValue =
            horizontalScrollBar()->value() + visualRect(current).topLeft().x() - d->frozenTableBehind->columnWidth(0);
        horizontalScrollBar()->setValue(newValue);
    }
    return current;
}

void QhTableWidget::scrollTo(const QModelIndex &index, ScrollHint hint)
{
    if (d->bFrozenTable) {
        QTableWidget::scrollTo(index, hint);
    } else {
        if (index.column() > 0 || (d->frozenTableFront && !d->frozenTableFront->isVisible()))
            QTableView::scrollTo(index, hint);
        if (index.column() > 0 || (d->frozenTableBehind && !d->frozenTableBehind->isVisible()))
            QTableView::scrollTo(index, hint);
    }
}

QhTableWidgetPrivate::QhTableWidgetPrivate(QhTableWidget *tbw) : tableWidget(tbw)
{
}

QhTableWidgetPrivate::~QhTableWidgetPrivate()
{
}

void QhTableWidgetPrivate::init()
{
    hHeaderView = new QhHeaderView(Qt::Horizontal);
    hHeaderView->setSectionResizeMode(QHeaderView::Fixed); // 默认列不能拖动
    tableWidget->setHorizontalHeader(hHeaderView);

    tableWidget->horizontalScrollBar()->installEventFilter(this);
    connect(tableWidget->horizontalScrollBar(), &QAbstractSlider::valueChanged, this, [this](int) {
        if (bFrozenTable)
            return;
        updateOverlapFrozenTable();
    });
    connect(tableWidget->horizontalScrollBar(), &QAbstractSlider::rangeChanged, this, [this](int, int) {
        if (bFrozenTable)
            return;
        updateOverlapFrozenTable();
    });
}

void QhTableWidgetPrivate::initFrozenTable()
{
    if (!bInitFrozenTableFront && !bInitFrozenTableBehind) {
        // 滚动条同步
        connect(tableWidget->horizontalHeader(), &QHeaderView::sectionResized, this,
            [this](int logicalIndex, int /* oldSize */, int newSize) {
                if (frozenTableFront) {
                    int colCount = frozenTableFront->columnCount();
                    if (logicalIndex >= 0 && logicalIndex < colCount) {
                        frozenTableFront->setColumnWidth(logicalIndex, newSize);
                    }
                }
                if (frozenTableBehind) {
                    int col = columnToFrozenBehind(logicalIndex);
                    if (col >= 0) {
                        frozenTableBehind->setColumnWidth(col, newSize);
                    }
                }
                updateFrozenTableGeometry();
            });

        connect(tableWidget->verticalHeader(), &QHeaderView::sectionResized, this,
            [this](int logicalIndex, int /* oldSize */, int newSize) {
                if (frozenTableFront)
                    frozenTableFront->setRowHeight(logicalIndex, newSize);
                if (frozenTableBehind)
                    frozenTableBehind->setRowHeight(logicalIndex, newSize);
            });
    }

    if (frozenTableFront && !bInitFrozenTableFront) {
        bInitFrozenTableFront = true;
        connect(frozenTableFront->verticalScrollBar(), &QAbstractSlider::valueChanged, tableWidget->verticalScrollBar(),
            &QAbstractSlider::setValue);
        connect(tableWidget->verticalScrollBar(), &QAbstractSlider::valueChanged, frozenTableFront->verticalScrollBar(),
            &QAbstractSlider::setValue);
        frozenTableFront->setVerticalScrollMode(QTableWidget::ScrollPerPixel);
    }

    if (frozenTableBehind && !bInitFrozenTableBehind) {
        bInitFrozenTableBehind = true;
        connect(frozenTableBehind->verticalScrollBar(), &QAbstractSlider::valueChanged,
            tableWidget->verticalScrollBar(), &QAbstractSlider::setValue);
        connect(tableWidget->verticalScrollBar(), &QAbstractSlider::valueChanged,
            frozenTableBehind->verticalScrollBar(), &QAbstractSlider::setValue);
        frozenTableBehind->setVerticalScrollMode(QTableWidget::ScrollPerPixel);
        tableWidget->verticalScrollBar()->installEventFilter(this);
    }

    tableWidget->setHorizontalScrollMode(QTableWidget::ScrollPerPixel);
    tableWidget->setVerticalScrollMode(QTableWidget::ScrollPerPixel);

    updateItemSize();
    updateFrozenTableGeometry();
}

void QhTableWidgetPrivate::initFrozenTable(QhTableWidget **tb, int columnCount)
{
    (*tb) = new QhTableWidget(tableWidget);
    (*tb)->d->bFrozenTable = true;
    (*tb)->verticalHeader()->setVisible(false);
    (*tb)->hHeaderView()->setSectionResizeMode(QHeaderView::Fixed); // 默认列不能拖动
    (*tb)->hHeaderView()->setFrozenHeader(true);
    (*tb)->setColumnCount(columnCount);
    (*tb)->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    (*tb)->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    (*tb)->setStyleSheet("QTableWidget{border: none}");
    (*tb)->setMinimumWidth(1);
}

void QhTableWidgetPrivate::updateItemSize()
{
    if (bFrozenTable)
        return;

    int w = tableWidget->horizontalHeader()->width();
    int usedWidth = 0;

    int fillRemainWidth = 0, avgAddWidth = 0, hiddenCount = 0;
    for (int col = 0; col < hItems.size(); ++col) {
        auto &item = hItems[col];
        item->setIndex(col);
        if (tableWidget->isColumnHidden(col)) {
            ++hiddenCount;
            continue;
        }
        if (item->isFillRemainSize()) {
            fillRemainWidth = item->size();
        } else {
            usedWidth += item->size();
        }
    }
    int fillw = 0;
    if (bExceedAverageAdd) {
        int rw = w - usedWidth;
        int tw = rw - fillRemainWidth;
        int wcnt = tableWidget->columnCount() - hiddenCount - (frozenTableFront ? frozenTableFront->columnCount() : 0);
        if (rw > fillRemainWidth) {
            avgAddWidth = tw / wcnt;
        }
        fillw = tw - (avgAddWidth * wcnt);
    }

    for (int col = 0; col < hItems.size(); ++col) {
        auto &item = hItems[col];
        if (tableWidget->isColumnHidden(col))
            continue;

        if (bExceedAverageAdd && avgAddWidth > 0) {
            if (frozenTableFront && col < frozenTableFront->columnCount()) {
                tableWidget->setColumnWidth(col, item->size());
            } else {
                tableWidget->setColumnWidth(col, item->size() + avgAddWidth + (col == hItems.size() - 1 ? fillw : 0));
            }
        } else {
            if (item->isFillRemainSize()) {
                int fw = w - usedWidth;
                if (fw < item->size())
                    fw = item->size();
                tableWidget->setColumnWidth(col, fw);
            } else {
                tableWidget->setColumnWidth(col, item->size());
            }
        }
    }
    updateOverlapFrozenTable();
}

void QhTableWidgetPrivate::updateFrozenTableGeometry(int behindWidth)
{
    if (frozenTableFront) {
        int x = tableWidget->verticalHeader()->width() + tableWidget->frameWidth();
        int y = tableWidget->frameWidth();
        int w = 0;
        for (int n = 0; n < frozenTableFront->columnCount(); ++n) {
            w += tableWidget->columnWidth(n);
        }
        int h = tableWidget->viewport()->height() + tableWidget->horizontalHeader()->height();
        frozenTableFront->setGeometry(x, y, w, h);
    }

    if (frozenTableBehind) {
        int w = behindWidth;
        int colCount = frozenTableBehind->columnCount();
        if (behindWidth < 0 && colCount > 0) {
            w = 0;
            for (int n = 0; n < colCount; ++n) {
                int col = columnFromFrozenBehind(n);
                w += tableWidget->columnWidth(col);
            }
        }
        // w -= 1;
        int vsw = tableWidget->verticalScrollBar()->isVisible() ? tableWidget->verticalScrollBar()->width() : 0;
        int x = tableWidget->width() - w - vsw - tableWidget->verticalHeader()->width() - tableWidget->frameWidth();
        int y = tableWidget->frameWidth();
        int h = tableWidget->viewport()->height() + tableWidget->horizontalHeader()->height();
        frozenTableBehind->setGeometry(x, y, w, h);
    }
}

int QhTableWidgetPrivate::columnToFrozenBehind(int column)
{
    if (!frozenTableBehind)
        return -1;

    int n = tableWidget->columnCount() - frozenTableBehind->columnCount();
    return column - n;
}

int QhTableWidgetPrivate::columnFromFrozenBehind(int column)
{
    if (!frozenTableBehind)
        return -1;

    int n = tableWidget->columnCount() - frozenTableBehind->columnCount();
    return column + n;
}

bool QhTableWidgetPrivate::eventFilter(QObject *obj, QEvent *event)
{
    if (!bFrozenTable) {
        switch (event->type()) {
        case QEvent::Show:
        case QEvent::Hide:
            if (obj == tableWidget->horizontalScrollBar())
                updateOverlapFrozenTable();
            updateFrozenTableGeometry();
            break;
        default:
            break;
        }
    }
    return QObject::eventFilter(obj, event);
}

void QhTableWidgetPrivate::updateOverlapFrozenTable()
{
    if (bFrozenTable)
        return;

    bool bOFront = false, bOBehind = false;
    if (frozenTableFront) {
        auto *sbar = tableWidget->horizontalScrollBar();
        if (!sbar || !sbar->isVisible() || sbar->value() == sbar->minimum()) {
            bOFront = false;
        } else {
            bOFront = true;
        }
    }
    if (frozenTableBehind) {
        auto *sbar = tableWidget->horizontalScrollBar();
        if (!sbar || !sbar->isVisible() || sbar->value() == sbar->maximum()) {
            bOBehind = false;
        } else {
            bOBehind = true;
        }
    }

    if (bOverlapInitFirst) {
        bOverlapFrozenTableFront = bOFront;
        bOverlapFrozenTableBehind = bOBehind;
        if (funcOverlapFrozenTableFront && frozenTableFront)
            funcOverlapFrozenTableFront(frozenTableFront, bOverlapFrozenTableFront);
        if (funcOverlapFrozenTableBehind && frozenTableBehind)
            funcOverlapFrozenTableBehind(frozenTableBehind, bOverlapFrozenTableBehind);
    } else {
        if (bOFront != bOverlapFrozenTableFront) {
            bOverlapFrozenTableFront = bOFront;
            if (funcOverlapFrozenTableFront && frozenTableFront)
                funcOverlapFrozenTableFront(frozenTableFront, bOverlapFrozenTableFront);
        }
        if (bOBehind != bOverlapFrozenTableBehind) {
            bOverlapFrozenTableBehind = bOBehind;
            if (funcOverlapFrozenTableBehind && frozenTableBehind)
                funcOverlapFrozenTableBehind(frozenTableBehind, bOverlapFrozenTableBehind);
        }
    }
}
