#ifndef GENERALWIDGET_H
#define GENERALWIDGET_H

#include <QPushButton>
#include <qhlabel.h>

#ifdef Q_OS_WIN
#define CODE_REFPOS QString("参考代码位置[%1 : %2]").arg(__FUNCSIG__).arg(__LINE__)
#else
#define CODE_REFPOS QString("参考代码位置[%1 : %2]").arg(__PRETTY_FUNCTION__).arg(__LINE__)
#endif

class GeneralWidget
{
public:
    GeneralWidget();

    static QWidget *createGroupTitle(const QString &title, const QString &refPos);

    static QPushButton *createDefButton(const QString &text);
};

#endif // GENERALWIDGET_H
