#ifndef QHPAGING_H
#define QHPAGING_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QHBoxLayout>
#include "qhlineedit.h"
#include "QH_global.h"

class QhPagingPrivate;

class QTHANDY_EXPORT QhPaging : public QWidget
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhPaging)

    /// Minimum width of page switching button
    Q_PROPERTY_EX(int, ButtonPageMinWidth)
    Q_PROPERTY_EX(int, ButtonPageFixedHeight)
    Q_PROPERTY_EX(int, ButtonFixedSize)

public:
    QhPaging(QWidget *parent = nullptr);
    /// @brief align 分页控件对齐，只支持 AlignLeft，AlignRight，AlignHCenter
    QhPaging(Qt::Alignment align, QWidget *parent = nullptr);
    ~QhPaging();

    /// @brief 设置分页控件编号，建议设置成唯一编号，通过该编号记录分页大小
    /// 设置改编号后，可以不用调用setPageSize
    void setPageCode(const QString &code);

    /// @brief 每页显示几条数据列表（可以切换每页显示几条数据）
    QList<QPair<int, QString> > pageSizeList();

    /// @brief 数据总条数
    int totalNumber();

    /// @brief 数据总页数
    int totalPage();

    /// @brief 每页显示几条数据
    int pageSize();

    /// @brief 当前是第几页
    int pageIndex();

    int getButtonPageMinWidth();

    int getButtonFixedSize() const;

    int getButtonPageFixedHeight() const;

    /// @brief 设置页面数量下拉列表
    void setPageSizeList(const QList<QPair<int, QString> > &lists);

    /// @brief 设置数据总数量（会根据每页数量计算有多少也）
    void setTotalNumber(int n);

    /// @brief 设置总页数
    void setTotalPage(int n);

    /// @brief 设置每页数量
    void setPageSize(int n);

    /// @brief 设置在第几页
    void setPageIndex(int n);

    void setButtonPageMinWidth(int width);
    void setButtonPageFixedHeight(int h);
    void setButtonFixedSize(int size);

    QHBoxLayout *layoutTotal() const;
    QHBoxLayout *layoutPageJump() const;
    QhLineEdit *lineEditPageJump() const;

    void setLabelTotalVisible(bool b);
    void setPageJumpVisible(bool b);
    void setPageSizeBoxVisible(bool b);

signals:
    /// @brief 页面索引变化
    void pageIndexChanged(int index);

    /// @brief pageSizeChanged
    void pageSizeChanged(int size);
};

class QTHANDY_EXPORT QhPagingSizeProxy
{
    friend class QhPagingSizeManage;

public:
    virtual ~QhPagingSizeProxy();

    /// @brief 获取应用名称
    QString appName() const;

    /// @brief 设置应用名称
    void setAppName(const QString &name);

protected:
    /// @brief 添加页面数量
    /// @param pageCode: 页面编号
    /// @param pageSize: 页面数量
    virtual void set(const QString &pageCode, int pageSize);

    /// @brief 删除页面数量
    virtual void remove(const QString &pageCode);

    /// @brief 获取页面数量
    virtual int get(const QString &pageCode);

private:
    QString getFilePath() const;
    void save(const QString &removeCode);

    QString _appName;
    QMap<QString, int> _sizes;
};

class QTHANDY_EXPORT QhPagingSizeManage : public QObject
{
    Q_OBJECT

public:
    static QhPagingSizeManage *instance();

    QhPagingSizeManage();
    ~QhPagingSizeManage();

    bool isRecord() const;
    void setRecord(bool b);

    QhPagingSizeProxy *proxy() const;

    void setProxy(QhPagingSizeProxy *proxy);

    int get(const QString &pageCode);
    void set(const QString &pageCode, int pageSize);
    void remove(const QString &pageCode);

private:
    bool _bRecord;
    QhPagingSizeProxy *_proxy;
};

#endif // QHPAGING_H
