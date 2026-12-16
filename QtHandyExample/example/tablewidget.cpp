#include "tablewidget.h"
#include <QGraphicsDropShadowEffect>
#include <qhtablewidget.h>
#include <qhtablewidgetitem.h>
#include <qhheaderviewitem.h>
#include <qhheaderview.h>
#include <qhwidgetzoom.h>
#include <qhstyleditemdelegate.h>

Qt::Alignment tableTextAlign()
{
    return Qt::AlignLeft | Qt::AlignVCenter;
}

void initTableStyle(QhTableWidget *tableWidget)
{
    int headerH = QhWidgetZoom::instance().calcZoomSize(54);
    tableWidget->verticalHeader()->setVisible(false);
    tableWidget->horizontalHeader()->setDefaultAlignment(tableTextAlign());
    if (tableWidget->hHeaderViewFront())
        tableWidget->hHeaderViewFront()->setDefaultAlignment(tableTextAlign());
    if (tableWidget->hHeaderViewBehind())
        tableWidget->hHeaderViewBehind()->setDefaultAlignment(tableTextAlign());
    tableWidget->horizontalHeader()->setFixedHeight(headerH);

    tableWidget->setShowGrid(false);
    if (tableWidget->frozenTableFront()) {
        tableWidget->frozenTableFront()->setShowGrid(false);
        tableWidget->frozenTableFront()->horizontalHeader()->setFixedHeight(headerH);
    }
    if (tableWidget->frozenTableBehind()) {
        tableWidget->frozenTableBehind()->setShowGrid(false);
        tableWidget->frozenTableBehind()->horizontalHeader()->setFixedHeight(headerH);
    }

    // 禁止所有编辑触发（双击、F2、任意键都不进编辑）
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    // 允许选择整块/单元格，这样可以用鼠标拖选、Ctrl+C 复制
    tableWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectItems);

    static QColor s_tgcolor(0, 0, 0, 20);
    auto processGSEffect = [](QTableWidget *table, bool bOverlap, bool bFront) {
        auto *shadow = static_cast<QGraphicsDropShadowEffect *>(table->graphicsEffect());
        if (shadow) {
            shadow->setColor(bOverlap ? s_tgcolor : Qt::transparent);
        } else if (bOverlap) {
            shadow = new QGraphicsDropShadowEffect;
            shadow->setBlurRadius(16);
            shadow->setColor(s_tgcolor);
            shadow->setOffset(bFront ? 5 : -5, 0);
            table->setGraphicsEffect(shadow);
        }
    };
    tableWidget->setFuncOverlapFrozenTableFront(
        [processGSEffect](QTableWidget *table, bool bOverlap) { processGSEffect(table, bOverlap, true); });
    tableWidget->setFuncOverlapFrozenTableBehind(
        [processGSEffect](QTableWidget *table, bool bOverlap) { processGSEffect(table, bOverlap, false); });
}

TableWidget::TableWidget(QWidget *parent) : QScrollArea(parent)
{
    auto *contentWidget = new QWidget;
    this->setWidget(contentWidget);
    this->setWidgetResizable(true);

    auto *ly = new QVBoxLayout(contentWidget);
    if (1) {
        int paddingLeft = 12;
        QMargins itemMgs(paddingLeft, 8, 0, 8);
        QMargins itemMgs2(0, 8, 0, 8);
        auto createLine = []() {
            auto *line = new QLabel;
            line->setFixedWidth(1);
            line->setStyleSheet("background: #B7B4B4");
            return line;
        };
        auto layoutItem = [createLine, itemMgs](
                              QHBoxLayout *ly, QLabel *labelName, QPushButton *buttonOrder, QPushButton *buttonFilter) {
            ly->setContentsMargins(itemMgs);
            ly->addWidget(labelName);
            ly->addWidget(buttonOrder);
            ly->addWidget(buttonFilter);
            ly->addStretch(1);
            ly->setSpacing(10);

            ly->addWidget(createLine());
        };
        auto labelAddLine = [createLine](QhHeaderViewItem *item, const QMargins &itemMgs,
                                bool bFirstLine = false) -> QhHeaderViewItem * {
            auto *ly = static_cast<QHBoxLayout *>(item->layout());
            ly->setContentsMargins(itemMgs);

            if (bFirstLine) {
                auto *line = createLine();
                line->setStyleSheet("background: transparent");
                ly->insertWidget(0, line);
            }
            ly->addWidget(createLine());
            return item;
        };

        auto *tableWidget = new QhTableWidget;
        tableWidget->openFrozenTableFront(2);
        tableWidget->openFrozenTableBehind(1);
        initTableStyle(tableWidget);

        auto *delegate = new QhStyledItemDelegate;
        delegate->setPaddingLeft(paddingLeft);
        delegate->setPaddingLeftColumns({2, 3, 4, 5, 6, 7});
        tableWidget->setItemDelegate(delegate);

        // tableWidget->setMouseTracking(true);
        // tableWidget->viewport()->setMouseTracking(true);

        connect(tableWidget, &QhTableWidget::sortOrderChanged, this, &TableWidget::onSortOrderChanged);
        connect(tableWidget, &QhTableWidget::filterFinished, this, &TableWidget::onFilterFinished);

        QVector<QPair<QString, QVariant> > devs;
        for (int i = 0; i < 3; ++i) {
            devs.append({QString("TEST_%1").arg(i), i});
        }

        tableWidget->setHorizontalHeaderItems(
            {
                new QhTableWidgetItem("", QhWidgetZoom::instance().calcZoomSize(40),
                    labelAddLine(QhHeaderViewItem::createCheckBox(), itemMgs2, true)),
                new QhTableWidgetItem(tr(""), QhWidgetZoom::instance().calcZoomSize(60),
                    labelAddLine(QhHeaderViewItem::createLabel(tr("序号")), itemMgs2, true)),
                new QhTableWidgetItem(tr("姓名"), QhWidgetZoom::instance().calcZoomSize(200),
                    QhHeaderViewItem::createFilterText(tr("请输入姓名"), layoutItem)),
                new QhTableWidgetItem(tr("性别"), QhWidgetZoom::instance().calcZoomSize(120),
                    QhHeaderViewItem::createOrderFilterSChoice({{tr("男"), 0}, {tr("女"), 1}}, layoutItem)),
                new QhTableWidgetItem(
                    tr("年龄"), QhWidgetZoom::instance().calcZoomSize(100), QhHeaderViewItem::createOrder(layoutItem)),
                new QhTableWidgetItem(tr("省份"), QhWidgetZoom::instance().calcZoomSize(120),
                    QhHeaderViewItem::createOrderFilterMChoice(
                        {{tr("北京"), 0}, {tr("四川省"), 1}, {tr("新疆维吾尔自治区"), 2}, {tr("河南省"), 3},
                            {tr("广东省"), 4}, {tr("上海"), 5}},
                        layoutItem)),
                new QhTableWidgetItem(tr("身份证号码"), QhWidgetZoom::instance().calcZoomSize(260),
                    QhHeaderViewItem::createOrderFilterText(tr("请输入身份证号码"), layoutItem)),
                new QhTableWidgetItem("", QhWidgetZoom::instance().calcZoomSize(200),
                    labelAddLine(QhHeaderViewItem::createLabel(tr("住址"), Qt::AlignVCenter | Qt::AlignLeft), itemMgs),
                    true),
                new QhTableWidgetItem("", QhWidgetZoom::instance().calcZoomSize(100),
                    QhHeaderViewItem::createLabel(tr("操作"), Qt::AlignVCenter | Qt::AlignLeft, itemMgs)),
            },
            false);
        ly->addWidget(tableWidget);

        QList<TBData> datas;
        for (int i = 0; i < 100; ++i) {
            TBData data;
            data.name = tr("名称TEST");
            data.sex = i % 2;
            data.age = (12 + i) % 100;
            if (i % 2)
                data.province = tr("北京");
            else if (i % 3)
                data.province = tr("四川省");
            else if (i % 4)
                data.province = tr("新疆维吾尔自治区");
            else if (i % 5)
                data.province = tr("河南省");
            else if (i % 6)
                data.province = tr("广东省");
            else
                data.province = tr("上海");
            data.idCard = "511XXXXXXXXXXXXXXXXXX66" + QString::number(i);
            data.addr = data.province + "xxxxxxxxxxxxxx住址" + QString::number(i);
            datas.append(data);
        }
        m_datas = datas;
        setTableData(tableWidget, datas);
    }
    // ly->addStretch(1);
}

void TableWidget::enterPage()
{
    QhPage::enterPage();
}

void TableWidget::leavePage()
{
    QhPage::leavePage();
}

void TableWidget::onSortOrderChanged(int index, int sortOrder)
{
    auto *tableWidget = static_cast<QhTableWidget *>(sender());
    auto *item = tableWidget->horizontalHeaderItemAt(index);

    if (item->name() == "性别") {
        if (item->sortOrder() == QhHeaderViewItem::Order_Not) {
            setTableData(tableWidget, m_datas);
        } else {
            auto datas = m_datas;
            std::sort(datas.begin(), datas.end(), [item](TBData a, TBData b) {
                if (item->sortOrder() == QhHeaderViewItem::Order_Asc)
                    return a.sex > b.sex;
                else
                    return a.sex < b.sex;
            });
            setTableData(tableWidget, datas);
        }
    }
}

void TableWidget::onFilterFinished(int index, bool bFilter)
{
    Q_UNUSED(index)
    Q_UNUSED(bFilter)
}

void TableWidget::onFilter()
{
}


void TableWidget::setTableData(QhTableWidget *tableWidget, const QList<TBData> &datas)
{
    tableWidget->clearContents();
    tableWidget->setRowCount(datas.size());

    auto createItemWidget = []() -> QWidget * {
        auto *w = new QWidget;
        auto *ly = new QHBoxLayout(w);
        ly->setSpacing(8);
        ly->setContentsMargins(12, 0, 0, 0);

        auto *btn1 = new QPushButton(tr("编辑"));
        auto *btn2 = new QPushButton(tr("删除"));

        // 按钮样式参考资源文件[ main.css ]的[ 表格操作栏样式 ]
        btn1->setObjectName("pushButtonEdit");
        btn2->setObjectName("pushButtonDel");

        ly->addWidget(btn1);
        ly->addWidget(btn2);
        ly->addStretch(1);
        return w;
    };

    for (int i = 0; i < datas.size(); ++i) {
        auto data = datas.at(i);
        int col = 0;

        // checkbox
        auto *item = QhHeaderViewItem::createCheckBox();
        tableWidget->setCellWidget(i, col++, item);
        // 关联水平表头复选框
        tableWidget->associatedHorizontalHeaderCheckBoxStatus(item);

        tableWidget->setCellText(i, col++, QString::number(i + 1), Qt::AlignCenter);
        tableWidget->setCellText(i, col++, data.name, tableTextAlign());
        tableWidget->setCellText(i, col++, data.sex == 0 ? tr("男") : tr("女"), tableTextAlign());
        tableWidget->setCellText(i, col++, QString::number(data.age), tableTextAlign());
        tableWidget->setCellText(i, col++, data.province, tableTextAlign());
        tableWidget->setCellText(i, col++, data.idCard, tableTextAlign());
        tableWidget->setCellText(i, col++, data.addr, tableTextAlign());
        tableWidget->setCellWidget(i, col++, createItemWidget());

        tableWidget->setRowHeight(i, QhWidgetZoom::instance().calcZoomSize(36));
    }
}
