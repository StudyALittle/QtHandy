#ifndef QHMWCLOSECHOOSE_H
#define QHMWCLOSECHOOSE_H

/**
 * @file       qhmwclosechoose.h
 * @brief      关闭主界面时弹窗提示选择（退出程序、最小化打托盘）
 *
 * @author     wmz
 * @date       2026/10/27
 * @history
 */

#include <QHBoxLayout>
#include <QLabel>
#include "qhframelesswindow.h"
#include "QH_global.h"

class QhMWCloseChoosePrivate;

class QTHANDY_EXPORT QhMWCloseChoose : public QhFramelessDialog
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhMWCloseChoose)

public:
    QhMWCloseChoose(QWidget *parent = nullptr);
    ~QhMWCloseChoose();

    void setExitWay(Qh::ExitWay way);

    Qh::ExitWay exitWay() const;

    /// @brief 退出时是否打开该界面提示
    bool isExitTip() const;

    QLabel *labelIcon() const;
    QLabel *labelTitle() const;

    QPushButton *buttonOk() const;
    QPushButton *buttonClose() const;

    QHBoxLayout *layoutTitle() const;
    QHBoxLayout *layoutContent() const;
    QHBoxLayout *layoutBottom() const;
};

#endif // QHMWCLOSECHOOSE_H
