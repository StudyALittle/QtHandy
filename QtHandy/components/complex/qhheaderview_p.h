#ifndef QHHEADERVIEW_P_H
#define QHHEADERVIEW_P_H

#include <QPushButton>
#include <QCheckBox>
#include <QRadioButton>
#include <QLineEdit>
#include <QLabel>
#include <QScrollArea>
#include <QVBoxLayout>
#include "qhfloating.h"
#include "qhheaderview.h"
#include "qhheaderviewitem.h"

class QhHeaderViewFilter;

class QhHeaderViewPrivate : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(QhHeaderViewPrivate)

public:
    QhHeaderViewPrivate(QhHeaderView *hview);
    ~QhHeaderViewPrivate();

    void init();

    QhHeaderView *headerView;
    QMap<int, QhHeaderViewItem *> items;
    bool bFrozenHeader = false;
};

class QhHeaderViewItemPrivate : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(QhHeaderViewItemPrivate)

public:
    QhHeaderViewItemPrivate(QhHeaderViewItem *hviewitem);
    ~QhHeaderViewItemPrivate();

    void init(int wtype);
    void setButtonSortOrder(QhHeaderViewItem::SortOrder sortOrder);
    QhHeaderViewItem::SortOrder buttonSortOrder() const;

    QhHeaderViewItem *headerViewItem;
    QHBoxLayout *layoutMain;
    int wType;
    int fType;
    bool bFilterVisible = false;
    bool bFilter = false;
    bool bSortOrder = false;
    bool bColumnFilter = false;
    QhHeaderViewItem::SortOrder sortOrder = QhHeaderViewItem::Order_Not;
    QVector<QPair<QString, QVariant> > choiceNames;

    QString name;
    int index = -1;
    QLabel *labelName = nullptr;
    QCheckBox *checkBox = nullptr;

    QPushButton *buttonOrder = nullptr;
    QPushButton *buttonFilter = nullptr;

    QVector<QVariant> selectedDatas;
    QString placeholderText;
    QString searchText;

    QhTableWidget *tableWidget = nullptr;

    // ly, labelName, widgetOrder, buttonFilter
    QhHeaderViewItem::CB_LayoutContent layoutWidgetCB = nullptr;

protected slots:
    void onButtonOrder(bool clicked);
    void onButtonFilter();
};

class QhHeaderViewFilterPrivate : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(QhHeaderViewFilterPrivate)

public:
    QhHeaderViewFilterPrivate(QhHeaderViewFilter *viewFilter);
    ~QhHeaderViewFilterPrivate();

    void init(int fType);
    void setButtonData(QAbstractButton *button, const QVariant &data);
    QVariant buttonData(QAbstractButton *button) const;

    QhHeaderViewFilter *headerViewFilter;
    int fType; // QhHeaderViewItem::FilterType
    QLineEdit *lineEdit = nullptr;
    QButtonGroup *buttonGroup;

    QScrollArea *scrollArea;
    QWidget *widgetContent;
    QVBoxLayout *layoutContent;
    QWidget *widgetBottom;
    QPushButton *buttonFilter;
    QPushButton *buttonReset;

protected slots:
    void onButtonFilter();
    void onButtonReset();
};

class QhHeaderViewFilterPopup : public QhFloating
{
    Q_OBJECT

public:
    QhHeaderViewFilterPopup(QhHeaderViewFilter *filter, QWidget *parent = nullptr);

    QhHeaderViewFilter *filter;
};

#endif // QHHEADERVIEW_P_H
