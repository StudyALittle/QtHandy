#ifndef QHMWCLOSECHOOSE_P_H
#define QHMWCLOSECHOOSE_P_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QCheckBox>
#include <QButtonGroup>
#include "qhmwclosechoose.h"

class QhMWCloseChoosePrivate : public QObject
{
    Q_OBJECT

public:
    QhMWCloseChoosePrivate(QhMWCloseChoose *mwClose);
    ~QhMWCloseChoosePrivate();

    void init();

    QhMWCloseChoose *mwCloseChoose;

    QButtonGroup buttonGroup;

    QWidget *widgetTitle;
    QLabel *labelIcon;
    QLabel *labelTitle;
    QPushButton *buttonClose;

    QWidget *widgetContent;
    QRadioButton *radioButtonExitApp;
    QRadioButton *radioButtonToTray;

    QWidget *widgetBottom;
    QCheckBox *checkBoxNoTip;
    QPushButton *buttonOk;

    QHBoxLayout *layoutTitle;
    QHBoxLayout *layoutContent;
    QHBoxLayout *layoutBottom;
};

#endif // QHMWCLOSECHOOSE_P_H
