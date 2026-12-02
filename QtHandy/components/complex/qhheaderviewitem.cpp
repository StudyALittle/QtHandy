#include "qhheaderviewitem.h"
#include "qhheaderview_p.h"
#include <QHBoxLayout>
#include <QButtonGroup>
#include "qhwidgetutil.h"
#include "qhheaderviewfilter.h"

QhHeaderViewItem::QhHeaderViewItem(int wtype, CB_LayoutContent layoutWidgetCB, QWidget *parent) :
    QWidget(parent), d(new QhHeaderViewItemPrivate(this))
{
    d->layoutWidgetCB = layoutWidgetCB;
    d->init(wtype);
}

QhHeaderViewItem::QhHeaderViewItem(int filterType, const QVector<QPair<QString, QVariant> > &choiceNames,
    CB_LayoutContent layoutWidgetCB, QWidget *parent) :
    QWidget(parent), d(new QhHeaderViewItemPrivate(this))
{
    d->layoutWidgetCB = layoutWidgetCB;
    d->init(WT_Filter);
    setFilterType(filterType);
    setChoiceNames(choiceNames);
}

QhHeaderViewItem::~QhHeaderViewItem()
{
}

void QhHeaderViewItem::setName(const QString &name)
{
    d->name = name;
    if (d->labelName)
        d->labelName->setText(name);
}

void QhHeaderViewItem::setFilterVisible(bool b)
{
    d->bFilterVisible = b;
    if (d->buttonFilter)
        d->buttonFilter->setVisible(b);
}

void QhHeaderViewItem::setFilter(bool b)
{
    d->bFilter = b;
    if (d->buttonFilter) {
        d->buttonFilter->setProperty("filter_status", b ? "filter" : "");
        QhWidgetUtil::updateQssStyle(d->buttonFilter);
    }
}

void QhHeaderViewItem::setColumnFilterEnabled(bool b)
{
    d->bColumnFilter = b;
}

void QhHeaderViewItem::setSortOrderVisible(bool b)
{
    d->bSortOrder = b;
    if (d->buttonOrder)
        d->buttonOrder->setVisible(b);
}

void QhHeaderViewItem::setSortOrder(SortOrder sortOrder)
{
    if (d->sortOrder == sortOrder)
        return;

    d->sortOrder = sortOrder;
    if (d->buttonOrder) {
        d->setButtonSortOrder(sortOrder);
    }
    emit sortOrderChanged(d->index, sortOrder);
}

void QhHeaderViewItem::setFilterType(int filterType)
{
    d->fType = filterType;
}

void QhHeaderViewItem::setChoiceNames(const QVector<QPair<QString, QVariant> > &names)
{
    d->choiceNames = names;
}

void QhHeaderViewItem::setSelectedDatas(const QVector<QVariant> &datas)
{
    d->selectedDatas = datas;
}

void QhHeaderViewItem::setPlaceholderText(const QString &text)
{
    d->placeholderText = text;
}

void QhHeaderViewItem::setSearchText(const QString &text)
{
    d->searchText = text;
}

void QhHeaderViewItem::setOrderButtonSize(const QSize &size)
{
    if (d->buttonOrder)
        d->buttonOrder->setFixedSize(size);
}

void QhHeaderViewItem::setFilterButtonSize(const QSize &size)
{
    if (d->buttonFilter)
        d->buttonFilter->setFixedSize(size);
}

QCheckBox *QhHeaderViewItem::checkBox()
{
    return d->checkBox;
}

QString QhHeaderViewItem::name() const
{
    return d->name;
}

int QhHeaderViewItem::widgetType() const
{
    return d->wType;
}

bool QhHeaderViewItem::isFilterVisible(bool b)
{
    return d->bFilterVisible;
}

bool QhHeaderViewItem::isFilter() const
{
    return d->bFilter;
}

bool QhHeaderViewItem::isColumnFilterEnabled() const
{
    return d->bColumnFilter;
}

bool QhHeaderViewItem::isSortOrderVisible() const
{
    return d->bSortOrder;
}

QhHeaderViewItem::SortOrder QhHeaderViewItem::sortOrder() const
{
    return d->sortOrder;
}

int QhHeaderViewItem::filterType() const
{
    return d->fType;
}

QVector<QPair<QString, QVariant> > QhHeaderViewItem::choiceNames() const
{
    return d->choiceNames;
}

QVector<QVariant> QhHeaderViewItem::selectedDatas() const
{
    return d->selectedDatas;
}

QString QhHeaderViewItem::placeholderText() const
{
    return d->placeholderText;
}

QString QhHeaderViewItem::searchText() const
{
    return d->searchText;
}

QhTableWidget *QhHeaderViewItem::tableWidget() const
{
    return d->tableWidget;
}

QhHeaderViewItem *QhHeaderViewItem::createCheckBox()
{
    return new QhHeaderViewItem(QhHeaderViewItem::WT_CheckBox);
}

QhHeaderViewItem *QhHeaderViewItem::createLabel(const QString &name, Qt::Alignment align, const QMargins &mgs)
{
    auto *item = new QhHeaderViewItem(QhHeaderViewItem::WT_Custom);
    auto *label = new QLabel(name);
    label->setAlignment(align);

    auto *ly = new QHBoxLayout(item);
    ly->addWidget(label);
    ly->setContentsMargins(mgs);
    return item;
}

QhHeaderViewItem *QhHeaderViewItem::createItem(bool bOrder, bool bFilter, const QString &placeText, FilterType fType,
    const QVector<QPair<QString, QVariant> > &datas, CB_LayoutContent layoutWidgetCB, const QSize btnSize)
{
    auto *item = new QhHeaderViewItem(fType, datas, layoutWidgetCB);
    item->setPlaceholderText(placeText);
    item->setFilterVisible(bFilter);
    item->setSortOrderVisible(bOrder);
    item->setOrderButtonSize(btnSize);
    item->setFilterButtonSize(btnSize);
    return item;
}

QhHeaderViewItem *QhHeaderViewItem::createOrder(CB_LayoutContent layoutWidgetCB, const QSize btnSize)
{
    return createItem(true, false, QString(), QhHeaderViewItem::FT_Custom, {}, layoutWidgetCB, btnSize);
}

QhHeaderViewItem *QhHeaderViewItem::createFilterText(
    const QString &placeText, CB_LayoutContent layoutWidgetCB, const QSize btnSize)
{
    return createItem(false, true, placeText, QhHeaderViewItem::FT_Text, {}, layoutWidgetCB, btnSize);
}

QhHeaderViewItem *QhHeaderViewItem::createFilterMChoice(
    const QVector<QPair<QString, QVariant> > &datas, CB_LayoutContent layoutWidgetCB, const QSize btnSize)
{
    return createItem(false, true, QString(), QhHeaderViewItem::FT_MChoice, datas, layoutWidgetCB, btnSize);
}

QhHeaderViewItem *QhHeaderViewItem::createFilterSChoice(
    const QVector<QPair<QString, QVariant> > &datas, CB_LayoutContent layoutWidgetCB, const QSize btnSize)
{
    return createItem(false, true, QString(), QhHeaderViewItem::FT_SChoice, datas, layoutWidgetCB, btnSize);
}

QhHeaderViewItem *QhHeaderViewItem::createOrderFilterText(
    const QString &placeText, CB_LayoutContent layoutWidgetCB, const QSize btnSize)
{
    return createItem(true, true, placeText, QhHeaderViewItem::FT_Text, {}, layoutWidgetCB, btnSize);
}

QhHeaderViewItem *QhHeaderViewItem::createOrderFilterMChoice(
    const QVector<QPair<QString, QVariant> > &datas, CB_LayoutContent layoutWidgetCB, const QSize btnSize)
{
    return createItem(true, true, QString(), QhHeaderViewItem::FT_MChoice, datas, layoutWidgetCB, btnSize);
}

QhHeaderViewItem *QhHeaderViewItem::createOrderFilterSChoice(
    const QVector<QPair<QString, QVariant> > &datas, CB_LayoutContent layoutWidgetCB, const QSize btnSize)
{
    return createItem(true, true, QString(), QhHeaderViewItem::FT_SChoice, datas, layoutWidgetCB, btnSize);
}

void QhHeaderViewItem::setIndex(int index)
{
    d->index = index;
}

void QhHeaderViewItem::setTableWidget(QhTableWidget *tableWidget)
{
    d->tableWidget = tableWidget;
}

QhHeaderViewFilter *QhHeaderViewItem::createViewFilter(int ftype)
{
    return new QhHeaderViewFilter(ftype);
}

QhHeaderViewItemPrivate::QhHeaderViewItemPrivate(QhHeaderViewItem *hviewitem) : headerViewItem(hviewitem)
{
}

QhHeaderViewItemPrivate::~QhHeaderViewItemPrivate()
{
}

void QhHeaderViewItemPrivate::init(int wtype)
{
    this->wType = wtype;
    if (wtype == QhHeaderViewItem::WT_Custom)
        return;

    layoutMain = new QHBoxLayout(headerViewItem);
    switch (wType) {
    case QhHeaderViewItem::WT_CheckBox: {
        checkBox = new QCheckBox;
        layoutMain->addStretch(1);
        layoutMain->addWidget(checkBox);
        layoutMain->addStretch(1);
        layoutMain->setSpacing(0);
        layoutMain->setContentsMargins(0, 0, 0, 0);
        connect(checkBox, &QCheckBox::stateChanged, this,
            [this](int state) { emit headerViewItem->checkStateChanged(index, state); });
        break;
    }
    default: {
        labelName = new QLabel(name);
        buttonOrder = new QPushButton;
        buttonOrder->setObjectName("ButtonOrder");
        buttonOrder->setFixedSize(16, 26);
        buttonFilter = new QPushButton;
        buttonFilter->setObjectName("ButtonFilter");
        buttonFilter->setFixedSize(16, 16);
        // buttonFilter->setCheckable(true);

        if (layoutWidgetCB) {
            layoutWidgetCB(layoutMain, labelName, buttonOrder, buttonFilter);
        } else {
            layoutMain->addWidget(labelName);
            layoutMain->addWidget(buttonOrder);
            layoutMain->addWidget(buttonFilter);
            layoutMain->addStretch(1);
            layoutMain->setContentsMargins(0, 0, 0, 0);
            layoutMain->setSpacing(10);
        }

        headerViewItem->setSortOrderVisible(false);
        headerViewItem->setSortOrder(QhHeaderViewItem::Order_Not);
        headerViewItem->setFilterVisible(false);
        headerViewItem->setFilter(false);

        connect(buttonOrder, &QPushButton::clicked, this, &QhHeaderViewItemPrivate::onButtonOrder);
        connect(buttonFilter, &QPushButton::clicked, this, &QhHeaderViewItemPrivate::onButtonFilter);
    }
    }
}

void QhHeaderViewItemPrivate::setButtonSortOrder(QhHeaderViewItem::SortOrder sortOrder)
{
    switch (sortOrder) {
    case QhHeaderViewItem::Order_Not: {
        buttonOrder->setProperty("sort_order", "");
        break;
    }
    case QhHeaderViewItem::Order_Asc: {
        buttonOrder->setProperty("sort_order", "asc");
        break;
    }
    case QhHeaderViewItem::Order_Desc: {
        buttonOrder->setProperty("sort_order", "desc");
        break;
    }
    default:
        break;
    }
    QhWidgetUtil::updateQssStyle(buttonOrder);
}

QhHeaderViewItem::SortOrder QhHeaderViewItemPrivate::buttonSortOrder() const
{
    QString str = buttonOrder->property("sort_order").toString();
    if (str == "asc") {
        return QhHeaderViewItem::Order_Asc;
    } else if (str == "desc") {
        return QhHeaderViewItem::Order_Desc;
    } else {
        return QhHeaderViewItem::Order_Not;
    }
}

void QhHeaderViewItemPrivate::onButtonOrder(bool clicked)
{
    Q_UNUSED(clicked)

    if (!bSortOrder)
        return;

    auto order = buttonSortOrder();
    if (order == QhHeaderViewItem::Order_Not)
        order = QhHeaderViewItem::Order_Asc;
    else if (order == QhHeaderViewItem::Order_Asc)
        order = QhHeaderViewItem::Order_Desc;
    else
        order = QhHeaderViewItem::Order_Not;
    headerViewItem->setSortOrder(order);
}

void QhHeaderViewItemPrivate::onButtonFilter()
{
    // 弹出界面
    QPoint pos(0, 0);
    pos = buttonFilter->mapTo(headerViewItem->tableWidget(), pos);

    auto *popup = new QhHeaderViewFilterPopup(headerViewItem->createViewFilter(fType), headerViewItem->tableWidget());
    popup->setAttribute(Qt::WA_DeleteOnClose);
    connect(popup, &QhHeaderViewFilterPopup::closed, this, [popup]() { popup->close(); });
    connect(popup->filter, &QhHeaderViewFilter::filterFinished, this, [popup, this](bool bFilter) {
        headerViewItem->setFilter(bFilter);
        if (bFilter) {
            headerViewItem->setSelectedDatas(popup->filter->selectedDatas());
            headerViewItem->setSearchText(popup->filter->searchText());
        } else {
            headerViewItem->setSelectedDatas({});
            headerViewItem->setSearchText(QString());
        }
        popup->close();
        emit headerViewItem->filterFinished(index, bFilter);
    });
    popup->setCloseAtFocusOut(true);
    QString strEnd("   ");
    for (int i = 0; i < choiceNames.size(); ++i) {
        auto name = choiceNames.at(i);
        name.first += strEnd;
        choiceNames[i] = name;
    }
    popup->filter->setChoiceNames(choiceNames);
    if (!selectedDatas.isEmpty()) {
        popup->filter->setSelectedDatas(selectedDatas);
    }
    popup->filter->setPlaceholderText(placeholderText);
    popup->filter->setSearchText(searchText);
    popup->adjustSize();
    if (pos.x() + popup->width() > headerViewItem->tableWidget()->width()) {
        pos.setX(headerViewItem->tableWidget()->width() - popup->width());
    }
    popup->setMaximumHeight(350);
    popup->open(pos);

    for (int i = 0; i < choiceNames.size(); ++i) {
        auto name = choiceNames.at(i);
        name.first.remove(name.first.size() - strEnd.size(), strEnd.size());
        choiceNames[i] = name;
    }
    popup->filter->updateChoiceNames(choiceNames);
}

QhHeaderViewFilterPopup::QhHeaderViewFilterPopup(QhHeaderViewFilter *filter, QWidget *parent) :
    QhFloating(parent), filter(filter)
{
    this->setAttribute(Qt::WA_StyledBackground);
    this->setObjectName("HeaderViewFilterPopup");

    auto *ly = new QVBoxLayout(this);
    ly->addWidget(filter);
    ly->setSpacing(0);
    ly->setContentsMargins(0, 0, 0, 0);
}
