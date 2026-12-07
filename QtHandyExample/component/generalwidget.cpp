#include "generalwidget.h"
#include <QHBoxLayout>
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
    labelRefPos->setStyleSheet(QhWidgetZoom::instance().zoomQssPx(
        "QLabel{font-size: 14px; font-weight: 400; color: #2E96D0;"
        " image: url(:/resources/imgs/msg_info.svg); }"));

    ly->addWidget(labelTitle);
    ly->addWidget(labelRefPos);
    ly->addStretch(1);

    return w;
}
