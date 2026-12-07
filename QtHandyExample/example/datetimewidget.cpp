#include "datetimewidget.h"
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTime>
#include <QVariant>
#include <QScrollArea>
#include <qhlabel.h>
#include <qhdatetimepicker.h>
#include <qhtimepicker.h>
#include <qhdatepicker.h>
#include <qhlineeditdatetime.h>
#include <qhwidgetzoom.h>
#include "generalwidget.h"

DateTimeWidget::DateTimeWidget(QWidget *parent) : QWidget(parent)
{    
    auto createButton = [](const QString &name) -> QPushButton* {
        QString style =
            "QPushButton "
            "{ padding: 8px 12px; border-radius: 4px; border: 1px solid #DCDFE6; background: transparent; color: #606266; }\n"
            "QPushButton:hover"
            "{ color: #66B1FF; border-color: #DCDFE6; background: #ECF5FF; }\n"
            "QPushButton:pressed"
            "{ border-color: #66B1FF; }";

        auto *btn = new QPushButton(name);
        btn->setStyleSheet(QhWidgetZoom::instance().zoomQssPx(style));
        return btn;
    };

    // Facilitate international translation
    QhDatePicker::tnames() = {"年", "月", "日", {"一", "二", "三", "四", "五", "六", "日"}};

    auto *sw = new QScrollArea;
    auto *w = new QWidget;
    sw->setWidget(w);
    sw->setWidgetResizable(true);

    auto *mly = new QVBoxLayout(this);
    mly->setContentsMargins(0, 0, 0, 0);
    mly->addWidget(sw);

    auto *ly = new QVBoxLayout(w);
    ly->setSpacing(26);

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("日期时间选择器"), CODE_REFPOS);

        auto *btn1 = createButton(tr("时间选择器"));
        connect(btn1, &QPushButton::clicked, this, [btn1, this]() {
            auto *timePicker = new QhTimePicker;
            timePicker->setTime(QTime::fromString(btn1->text(), "HH:mm:ss"));
            timePicker->setAttribute(Qt::WA_DeleteOnClose);
            timePicker->adjustSize();
            connect(timePicker, &QhTimePicker::timed, this,
                [btn1](const QTime &time) { btn1->setText(time.toString("HH:mm:ss")); });
            timePicker->resize(260, 400);
            QhWidgetZoom::instance().zoomWidget(timePicker);
            timePicker->open(QCursor::pos());
        });

        auto *btn2 = createButton(tr("日期选择器"));
        connect(btn2, &QPushButton::clicked, this, [btn2, this]() {
            auto *datePicker = new QhDatePicker;
            datePicker->setDate(QDate::fromString(btn2->text(), "yyyy-MM-dd"));
            datePicker->setAttribute(Qt::WA_DeleteOnClose);
            datePicker->adjustSize();
            connect(datePicker, &QhDatePicker::dated, this, [datePicker, btn2](const QDate &date) {
                btn2->setText(date.toString("yyyy-MM-dd"));
                datePicker->close();
            });
            datePicker->setAttribute(Qt::WA_DeleteOnClose);
            QhWidgetZoom::instance().zoomWidget(datePicker);
            datePicker->open(QCursor::pos());
        });

        auto *btn3 = createButton(tr("日期范围选择器"));
        connect(btn3, &QPushButton::clicked, this, [btn3, this]() {
            static QhDatePicker::DRange s_drange = {QDate::currentDate(), QDate::currentDate()};
            auto *datePicker = new QhDatePicker(true);
            datePicker->setDate(s_drange);

            datePicker->setAttribute(Qt::WA_DeleteOnClose);
            datePicker->adjustSize();
            connect(datePicker, &QhDatePicker::dateRanged, this,
                [datePicker, btn3](const QPair<QDate, QDate> &dateRange) {
                    btn3->setText(
                        dateRange.first.toString("yyyy-MM-dd") + " 至 " + dateRange.second.toString("yyyy-MM-dd"));
                    s_drange = dateRange;
                    datePicker->close();
                });
            datePicker->setAttribute(Qt::WA_DeleteOnClose);
            QhWidgetZoom::instance().zoomWidget(datePicker);
            datePicker->open(QCursor::pos());
        });

        auto *btn4 = createButton(tr("日期时间选择器"));
        connect(btn4, &QPushButton::clicked, this, [btn4, this]() {
            auto *datePicker = new QhDateTimePicker;
            connect(datePicker, &QhDateTimePicker::datetimed, this,
                [btn4](const QDateTime &dateTime) { btn4->setText(dateTime.toString("yyyy-MM-dd HH:mm:ss")); });
            datePicker->setDateTime(QDateTime::fromString(btn4->text(), "yyyy-MM-dd HH:mm:ss"));
            datePicker->adjustSize();
            datePicker->setAttribute(Qt::WA_DeleteOnClose);
            QhWidgetZoom::instance().zoomWidget(datePicker);
            datePicker->open(QCursor::pos());
        });

        auto *btn5 = createButton(tr("日期时间范围选择器"));
        connect(btn5, &QPushButton::clicked, this, [btn5, this]() {
            static QhDateTimePicker::DTRange s_drange = {QDateTime::currentDateTime(), QDateTime::currentDateTime()};
            auto *datePicker = new QhDateTimePicker(true);
            connect(datePicker, &QhDateTimePicker::datetimeRanged, this,
                [btn5](const QPair<QDateTime, QDateTime> &dtrange) {
                    s_drange = dtrange;
                    btn5->setText(QhDateTimePicker::dateTimesToString(s_drange));
                });
            datePicker->setDateTime(s_drange);
            datePicker->adjustSize();
            datePicker->setAttribute(Qt::WA_DeleteOnClose);
            QhWidgetZoom::instance().zoomWidget(datePicker);
            datePicker->open(QCursor::pos());
        });

        gly->addWidget(title, 0, 0, 1, 6);
        gly->addWidget(btn1, 1, 0);
        gly->addWidget(btn2, 1, 1);
        gly->addWidget(btn3, 1, 2);
        gly->addWidget(btn4, 1, 3);
        gly->addWidget(btn5, 1, 4);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 5);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("日期选择器"), CODE_REFPOS);

        auto *lineEdit1 = new QhLineEditDateTime(QhLineEditDateTime::Date);
        lineEdit1->setMaximumWidth(300);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit1, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("时间选择器"), CODE_REFPOS);

        auto *lineEdit1 = new QhLineEditDateTime(QhLineEditDateTime::Time);
        lineEdit1->setMaximumWidth(300);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit1, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("日期范围选择器"), CODE_REFPOS);

        auto *lineEdit1 = new QhLineEditDateTime(QhLineEditDateTime::DateRange);
        lineEdit1->setMaximumWidth(300);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit1, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("日期时间选择器"), CODE_REFPOS);

        auto *lineEdit1 = new QhLineEditDateTime(QhLineEditDateTime::DateTime);
        lineEdit1->setMaximumWidth(300);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit1, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("日期时间范围选择器"), CODE_REFPOS);

        auto *lineEdit1 = new QhLineEditDateTime(QhLineEditDateTime::DateTimeRange);
        lineEdit1->setMaximumWidth(400);

        gly->addWidget(title, 0, 0, 1, 2);
        gly->addWidget(lineEdit1, 1, 0);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 1);
        ly->addLayout(gly);
    }
    ly->addStretch(1);

    QhWidgetZoom::instance().zoomWidget(this);
}

void DateTimeWidget::enterPage()
{
    QhPage::enterPage();
}

void DateTimeWidget::leavePage()
{
    QhPage::leavePage();
}
