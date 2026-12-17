#ifndef EXAMPLEWIDGET_H
#define EXAMPLEWIDGET_H

#include <QLabel>
#include <qhframelesswindow.h>
#include <qhpagemanager.h>
#include <qhsystemtrayicon.h>
#include <qhnavbar.h>
#include <qhnavbaritem.h>
#include <qhnavbarproxy.h>

class NavbarProxy : public QhNavbarProxy
{
    Q_OBJECT

public:
    enum PageID {
        Basic, // 基础
        Basic_Button,
        Basic_CheckBox,
        Basic_ComboBox,
        Basic_Label,
        Basic_LineEdit,
        Basic_TextEdit,
        Basic_ProgressBar,

        Complex, // 复杂
        Complex_DataTime,
        Complex_Table,
        Complex_Paging,

        Custom, // 自定义
        Custom_Popup
    };

    NavbarProxy();

protected:
    QWidget *createItemWidget(int level, QhNavbarItem *item) override;
    void setItemChecked(QhNavbarItem *item, bool bChekced) override;

    bool checkedBefore(QhNavbarItem *currentItem, QhNavbarItem *willItem) override;
    void childExpand(QhNavbarItem *item, bool bExpand) override;

    void updatePState(QhNavbarItem *item);
    void updatePStateL1(QhNavbarItem *item);
    void updatePStateL2(QhNavbarItem *parentItem, QhNavbarItem *item);
};

class ExampleWidget : public QhFramelessWidget, public QhPageManager
{
    Q_OBJECT

public:
    ExampleWidget(QWidget *parent = nullptr);
    ~ExampleWidget();

protected:
    void initNavbar();
    void initSystemTrayIcon();

    QWidget *enterPage(qint64 id) override;
    QWidget *createPage(qint64 id) override;

    void closeEvent(QCloseEvent *event) override;

private:
    QString m_appName;
    QhNavbar *m_navbar = nullptr;

    bool m_bExitApp = false;
    QhSystemTrayIcon *m_systemTrayIcon = nullptr;

    QLabel *m_labelBreadcrumb1;
    QLabel *m_labelBreadcrumb2;
};

#endif // EXAMPLEWIDGET_H
