#ifndef TABLEWIDGET_H
#define TABLEWIDGET_H

#include <QScrollArea>
#include <qhpage.h>
#include <qhtablewidget.h>

class TableWidget : public QScrollArea, public QhPage
{
    Q_OBJECT

public:
    TableWidget(QWidget *parent = nullptr);

    void enterPage() override;
    void leavePage() override;

protected slots:
    void onSortOrderChanged(int index, int sortOrder);
    void onFilterFinished(int index, bool bFilter);
    void onFilter();

protected:
    struct TBData {
        QString name;     // 姓名
        int sex;          // 性别
        int age;          // 年龄
        QString province; // 省份
        QString idCard;   // 身份证号码
        QString addr;     // 住址
    };

    void setTableData(QhTableWidget *tableWidget, const QList<TBData> &datas);

    QList<TBData> m_datas;
};

#endif // TABLEWIDGET_H
