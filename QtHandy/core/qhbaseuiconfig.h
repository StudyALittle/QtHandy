#ifndef QHBASEUICONFIG_H
#define QHBASEUICONFIG_H

/**
 * @file       qhbaseuiconfig.h
 * @brief      界面配置
 *
 * @author     wmz
 * @date       2026/10/27
 * @history
 */

#include <QObject>
#include <QString>
#include <QStringList>
#include <QJsonObject>
#include "QH_global.h"

class QhBaseUIConfigPrivate;

class QTHANDY_EXPORT QhBaseUIConfig
{
    Q_PRIVATE_VARIABLE(QhBaseUIConfig)

public:
    static QhBaseUIConfig &instance();

    QhBaseUIConfig();
    virtual ~QhBaseUIConfig();

    Qh::ZoomWay zoomWay() const;
    qreal customZoom() const;
    QString customZoomString() const;
    bool isExitTip() const;
    Qh::ExitWay exitWay() const;
    QStringList connectAddrs() const;
    QStringList userNames() const;
    bool isRemberUser() const;
    QString logPath() const;
    QString downloadPath() const;

    void setZoomWay(Qh::ZoomWay zoomWay);
    void setCustomZoom(const QString &customZoom);
    void setCustomZoom(qreal customZoom);
    void setExitTip(bool bExitTip);
    void setExitWay(Qh::ExitWay exitWay);
    void setConnectAddrs(const QStringList &connAddrs);
    void addConnectAddr(const QString &connAddr);
    void setUserNames(const QStringList &userNames);
    void addUserName(const QString &userName);
    void setRemberUser(bool bRemberUser);
    void setLogPath(const QString &logPath);
    void setDownloadPath(const QString &downloadPath);

    /// @brief 加载配置文件
    bool load(const QString &fileName = QString());

    /// @brief 保存配置文件
    bool save();

    /// @brief 保存配置文件
    bool save(const QString &fileName);

protected:
    /// @brief 读自定义数据（返回false，需要重新更新配置文件）
    virtual bool readConfig(QJsonObject &jsonObject);
    /// @brief 写自定义数据
    virtual void writeConfig(QJsonObject &jsonObject);
};

#endif // QHBASEUICONFIG_H
