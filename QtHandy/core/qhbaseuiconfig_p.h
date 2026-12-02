#ifndef QHBASEUICONFIG_P_H
#define QHBASEUICONFIG_P_H

#include "qhbaseuiconfig.h"

class QhBaseUIConfigPrivate : public QObject
{
    Q_OBJECT

public:
    QhBaseUIConfigPrivate(QhBaseUIConfig *uiConfig);
    ~QhBaseUIConfigPrivate();

    bool readFile(const QString &fileName);
    bool writeFile(const QString &fileName);
    bool writeFile(const QString &fileName, QJsonObject &jsonObject);

    QhBaseUIConfig *baseUiConfig;

    QString configPath;

    Qh::ZoomWay zoomWay = Qh::Zoom_On;     // 是否启用缩放
    QString customZoom = "1.0";            // 自定义缩放
    bool bExitTip = true;                  // 是否显示主窗口退出提示
    Qh::ExitWay exitWay = Qh::Exit_ToTray; // 退出窗口方式
    QStringList connectAddrs;              // 连接地址(主机名+端口)
    QStringList userNames;                 // 用户名列表
    bool bRemberUser = false;              // 是否记住用户名
    QString logPath;                       // 日志文件存储路径
    QString downloadPath;                  // 下载路径
};

#endif // QHBASEUICONFIG_P_H
