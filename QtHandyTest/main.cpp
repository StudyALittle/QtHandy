#include <QApplication>
#include <QDebug>
#include <QSharedPointer>
#include <qhradarchart.h>
#include <qhdtwrapper.h>
#include <qhsingletonprocess.h>
#include <qhwidgetutil.h>
#include <qhhueslider.h>
#include <qhsvpanel.h>
#include <qhcolorpicker.h>
#include <qhscreencolorpicker.h>
#include "widget.h"
#include "qsstest.h"
#include "testwidgettable.h"
#include "qhmcomboboxtest.h"
#include "testlogger.h"

//#define TEST_LOGGER

void testA(QString &&str)
{
    // do
}

void testB(QString &&str)
{
    testA(std::move(str));
}

void testC(QString &&str)
{
    testB(std::move(str));
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //    QssTest::testQssParser();

#ifdef TEST_LOGGER
    TestLogger tlogger;
    tlogger.test();
    return 0;
#endif

#if 1
    // qhpackdata
    {
        QSharedPointer<int> sptr = QSharedPointer<int>::create(5);
        qDebug() << "sptr 1: " << *sptr.get();
        *sptr.get() = 6;
        qDebug() << "sptr 2: " << *sptr.get();

        QhDTWrapper<int> wrap(5);
        qDebug() << "wrap 1: " << wrap();
        wrap = 6;
        qDebug() << "wrap 2: " << wrap.value();
    }

    if (1) {
        QhDTWrapper<int> pd1;
        qDebug() << "PData 1 isValid: " << pd1.isValid();
        pd1 = 1;
        qDebug() << "PData 1 isValid: " << pd1.isValid();
        qDebug() << "PData 1 value: " << pd1();

        QhDTWrapper<int> pd2(2);
        qDebug() << "PData 2 isValid: " << pd2.isValid();
        qDebug() << "PData 2 value: " << pd2.value();

        QhDTWrapper<QString *> pd3(new QString("Test QhPackData 1"));
        qDebug() << "PData 3 isValid: " << pd3.isValid();
        qDebug() << "PData 3 value: " << *(pd3.value());

        QhDTWrapper<QString *> pd4;
        pd4 = new QString("Test QhPackData 2");
        qDebug() << "PData 4 isValid: " << pd4.isValid();
        qDebug() << "PData 4 value: " << *(pd4.value());

        QhDTWrapper<QString *> pd5;
        pd5 = pd4;
        qDebug() << "PData 5 isValid: " << pd5.isValid();
        qDebug() << "PData 5 value: " << *(pd5.value());
    }

    // 使用场景，查询参数
    {
        struct SearchParam {
            QhDTWrapper<QString> name;
            QhDTWrapper<int> age;
            QhDTWrapper<int> sex;
            QhDTWrapper<QString *> content;
        };

        SearchParam param;
        param.name = "test";
        param.age = 12;
        param.content = new QString("Test content text....");

        auto testQuery = [](SearchParam param) {
            qDebug() << "Query params:";
            if (param.name.isValid())
                qDebug() << " name: " << param.name();
            if (param.age.isValid())
                qDebug() << " age: " << param.age();
            if (param.sex.isValid())
                qDebug() << " sex: " << param.sex();
            if (param.content.isValid())
                qDebug() << " content: " << *param.content();
        };
        testQuery(param);
    }
#endif

#if 1
    if (!QhSingletonProcess::instance().bind("test")) {
        qWarning() << "Process is already running.";
        QhSingletonProcess::instance().sendMessage(QhSingletonProcess::MT_Activated);
        QhSingletonProcess::instance().unbind();
        return 0;
    }
#endif

#if 0
    QhScreenColorPicker w;
    w.show();
#elif 1
    QhColorPicker w;
    w.setZoom(1.25);
    w.show();
#elif 0
    QhSVPanel w;
    w.setColor(Qt::red);
    w.show();
#elif 0
    QhHueSlider w(Qt::Vertical);
    w.show();
#elif 0
    Widget w;
    w.show();
#elif 0
    TestWidgetTable w;
    w.show();
#elif 1
    QhMComboBoxTest w;
    w.show();

    QObject::connect(
        &QhSingletonProcess::instance(), &QhSingletonProcess::receivedMessage, [&w](int type, const QString &data) {
            qDebug() << "Message received:" << type << data;
            if (type == QhSingletonProcess::MT_Activated) {
                QhWidgetUtil::activateWindow(&w);
            }
        });
#elif 1
    TestWidgetTable w;
    w.show();
#else
    QhRadarChart cw;
    cw.setData({
        {"test1", 9},
        {"test2_123456789", 6},
        {"test3", 8},
        {"test4", 3},
        {"test5", 9},
        {"test6_123456789", 4},
        {"test7", 6},
        {"test8", 2},
    });
    cw.show();
#endif
    bool ret = a.exec();
    QhSingletonProcess::instance().unbind();
    return ret;
}

//#include "main.moc"
