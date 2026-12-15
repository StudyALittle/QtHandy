#include "generalwidget.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <qhwidgetzoom.h>

GeneralWidget::GeneralWidget()
{
}

QWidget *GeneralWidget::createGroupTitle(const QString &title, const QString &refPos)
{
    auto *w = new QWidget;
    auto *ly = new QHBoxLayout(w);
    ly->setSpacing(6);
    ly->setContentsMargins(0, 0, 0, 0);

    auto *labelTitle = new QhLabel(title);
    labelTitle->setStyleSheet(QhWidgetZoom::instance().zoomQssPx("QLabel{font-size: 16px; font-weight: 600;}"));

    auto *labelRefPos = new QhLabel();
    labelRefPos->setToolTip(refPos);
    labelRefPos->setFixedSize(16, 16);
    labelRefPos->setStyleSheet(
        QhWidgetZoom::instance().zoomQssPx("QLabel{font-size: 14px; font-weight: 400; color: #2E96D0;"
                                           " image: url(:/resources/imgs/msg_info.svg); }"));

    ly->addWidget(labelTitle);
    ly->addWidget(labelRefPos);
    ly->addStretch(1);

    return w;
}

QPushButton *GeneralWidget::createDefButton(const QString &text)
{
    QString style =
        "QPushButton "
        "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: transparent; color: #606266; "
        "}\n"
        "QPushButton:hover"
        "{ color: #66B1FF; border-color: #DCDFE6; background: #ECF5FF; }\n"
        "QPushButton:pressed"
        "{ border-color: #66B1FF; }";

    auto *btn = new QPushButton(text);
    btn->setStyleSheet(QhWidgetZoom::instance().zoomQssPx(style));
    return btn;
}
