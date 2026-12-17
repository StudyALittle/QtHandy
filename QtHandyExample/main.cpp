#include <QDebug>
#include <QApplication>
#include <qhqssmanager.h>
#include <qhlogger.h>
#include <qhstyle.h>
#include <qhbaseuiconfig.h>
#include <qhwidgetzoom.h>
#include <qhfileutil.h>
#include <qhimageutil.h>
#include <qhstyle.h>
#include "examplewidget.h"

int main(int argc, char *argv[])
{
// Qt6.6版本高分辨率目前显示存在模糊等问题，关闭高分辨率
#if (QT_VERSION > QT_VERSION_CHECK(6, 0, 0))
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
#endif

    QApplication a(argc, argv);

    // 加载配置
    QhBaseUIConfig::instance().load();

    // QString testQss =
    //     "QPushButton { color: red; image: url(:/resources/imgs/close.svg); }\n"
    //     "#PushButton { color: red; image: url(:/resources/imgs/close.svg[#FF0000]); border: none; }";
    // qDebug().noquote() << "OutQss:\n" << QhStyle::qssReplaceSvgColor(testQss);

    // 日志功能
#if 1
    // 自定义日志子模块
    enum LMode { LOGModeSub = LoggerMCustom + 1 };

    // 默认启用主模块日志 Enable main module log by default
    {
        QhLoggerConfig logConfig;
        logConfig.bStart = true;
        logConfig.bOutConsole = true;
        logConfig.storageDirectory = QCoreApplication::applicationDirPath() + "/logger/modeMain";
        gHLOGgers->addModule()->start(logConfig, true);
    }

    // 添加子模块 Add submodule log
    {
        QhLoggerConfig logConfig;
        logConfig.bStart = true;
        logConfig.bSubThreadWrite = false;
        logConfig.storageDirectory = QCoreApplication::applicationDirPath() + "/logger/modeSub";
        gHLOGgers->addModule(LOGModeSub)->start(logConfig, false);
    }

    // 主模块写日志 The log is written to the main module
    HLOG_DEBUG("app start...");
    qDebug() << "app start";

    /// 子模块写日志 Write logs to sub-modules
    HLOGMD_INFO(LOGModeSub, "sub mode message");
    HLOGMD_INFO(LOGModeSub, "sub mode message 2");
#endif

#if 0
    // 界面缩放功能初始化
    qreal zoom = QhWidgetZoom::instance().defaultScreenZoom();
    HLOG_INFO(QString("default screen zoom: %1").arg(zoom));
    if (QhBaseUIConfig::instance().zoomWay() == Qh::Zoom_Off) {
        QhWidgetZoom::instance().setEnableZoom(false);
        HLOG_INFO("screen zoom off");
    } else {
        QhWidgetZoom::instance().setEnableZoom(true);
        if (QhBaseUIConfig::instance().zoomWay() == Qh::Zoom_Custom) {
            zoom = QhBaseUIConfig::instance().customZoom();
            HLOG_INFO(QString("use custom screen zoom: %1").arg(zoom));
        } else {
            HLOG_INFO(QString("follow system default zoom: %1").arg(zoom));
        }
        QhWidgetZoom::instance().setZoom(zoom);
    }
#else
    QhWidgetZoom::instance().setEnableZoom(true);
    QhWidgetZoom::instance().setZoom(1.25);
#endif

#if 1
    // 加载样式
    QStringList qssFiles = {":/resources/qss/base.css", ":/resources/qss/datetime.css", ":/resources/qss/navbar.css",
        ":/resources/qss/main.css", ":/resources/qss/popup.css"};
    QString qss;
    for (auto &fileName : qssFiles) {
        qss.append(QhFileUtil::readFileText(fileName));
    }
    qss = QhWidgetZoom::instance().zoomQssPx(
        qss, {"font-size", "radius", "padding", "padding-left", "padding-right", "padding-top", "padding-bottom",
                 "min-height", "qproperty-pFirstItemHeight"});
    qss = QhStyle::qssReplaceSvgColor(qss);
    qApp->setStyleSheet(qss);
#endif

    ExampleWidget w;
    w.showMaximized();

    auto ret = a.exec();

    // QhStyle::clearQssReplaceSvgFile();

    HLOG_DEBUG("app stop...");
    gHLOGgers->deleteAllModules(true);

    return ret;
}
