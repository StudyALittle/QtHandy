#include "qhbaseuiconfig.h"
#include "qhbaseuiconfig_p.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonValue>
#include <QFile>
#include <QTextStream>
#include <QStandardPaths>

#define CONFIG_READ_FIELD(Field, Cast, To)         \
    if (jBaseObj.contains(#Field)) {               \
        Field = Cast(jBaseObj.value(#Field).To()); \
    } else {                                       \
        jBaseObj[#Field] = Field;                  \
        bRSave = true;                             \
    }
#define CONFIG_WRITE_FIELD(Field) jBaseObj[#Field] = Field;

#define CONFIG_READ_SLISTFIELD(Field)                                    \
    if (jBaseObj.contains(#Field) && jBaseObj.value(#Field).isArray()) { \
        auto varList = jBaseObj.value(#Field).toArray().toVariantList(); \
        for (auto &var : varList) {                                      \
            Field.append(var.toString());                                \
        }                                                                \
    } else {                                                             \
        jBaseObj[#Field] = QJsonArray::fromStringList(Field);            \
        bRSave = true;                                                   \
    }
#define CONFIG_WRITE_SLISTFIELD(Field) jBaseObj[#Field] = QJsonArray::fromStringList(Field);

QhBaseUIConfigPrivate::QhBaseUIConfigPrivate(QhBaseUIConfig *uiConfig) : baseUiConfig(uiConfig)
{
}

QhBaseUIConfigPrivate::~QhBaseUIConfigPrivate()
{
}

bool QhBaseUIConfigPrivate::readFile(const QString &fileName)
{
    QString json;
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
        stream.setCodec("UTF-8");
#else
        stream.setEncoding(QStringConverter::Utf8);
#endif
        json = stream.readAll();
        file.close();
    }

    QJsonObject jMObj = QJsonDocument::fromJson(QByteArray::fromStdString(json.toStdString())).object();

    QJsonObject jBaseObj = jMObj.value("base").toObject();
    QJsonObject jCustomObj = jMObj.value("custom").toObject();

    bool bRSave = false;

    CONFIG_READ_FIELD(zoomWay, static_cast<Qh::ZoomWay>, toInt)
    CONFIG_READ_FIELD(customZoom, , toString)
    CONFIG_READ_FIELD(bExitTip, , toBool)
    CONFIG_READ_FIELD(exitWay, static_cast<Qh::ExitWay>, toInt)
    CONFIG_READ_SLISTFIELD(connectAddrs)
    CONFIG_READ_SLISTFIELD(userNames)
    CONFIG_READ_FIELD(bRemberUser, , toBool)
    CONFIG_READ_FIELD(logPath, , toString)
    CONFIG_READ_FIELD(downloadPath, , toString)

    bool bCSave = baseUiConfig->readConfig(jCustomObj);
    if (bRSave || bCSave) {
        QJsonObject obj;
        obj["base"] = jBaseObj;
        obj["custom"] = jCustomObj;
        return writeFile(fileName, obj);
    }
    return true;
}

bool QhBaseUIConfigPrivate::writeFile(const QString &fileName)
{
    QJsonObject jBaseObj;
    QJsonObject jCustomObj;

    CONFIG_WRITE_FIELD(zoomWay)
    CONFIG_WRITE_FIELD(customZoom)
    CONFIG_WRITE_FIELD(bExitTip)
    CONFIG_WRITE_FIELD(exitWay)
    CONFIG_WRITE_SLISTFIELD(connectAddrs)
    CONFIG_WRITE_SLISTFIELD(userNames)
    CONFIG_WRITE_FIELD(bRemberUser)
    CONFIG_WRITE_FIELD(logPath)
    CONFIG_WRITE_FIELD(downloadPath)

    baseUiConfig->writeConfig(jCustomObj);

    QJsonObject obj;
    obj["base"] = jBaseObj;
    obj["custom"] = jCustomObj;
    return writeFile(fileName, obj);
}

bool QhBaseUIConfigPrivate::writeFile(const QString &fileName, QJsonObject &jsonObject)
{
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream stream(&file);
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
        stream.setCodec("UTF-8");
        stream << QJsonDocument(jsonObject).toJson(QJsonDocument::Indented) << endl;
#else
        stream.setEncoding(QStringConverter::Utf8);
        stream << QJsonDocument(jsonObject).toJson(QJsonDocument::Indented) << Qt::endl;
#endif
        file.close();
        return true;
    }
    return false;
}

QhBaseUIConfig &QhBaseUIConfig::instance()
{
    static QhBaseUIConfig s_instance;
    return s_instance;
}

QhBaseUIConfig::QhBaseUIConfig() : d(new QhBaseUIConfigPrivate(this))
{
}

QhBaseUIConfig::~QhBaseUIConfig()
{
}

Qh::ZoomWay QhBaseUIConfig::zoomWay() const
{
    return d->zoomWay;
}

qreal QhBaseUIConfig::customZoom() const
{
    return d->customZoom.toDouble();
}

QString QhBaseUIConfig::customZoomString() const
{
    return d->customZoom;
}

bool QhBaseUIConfig::isExitTip() const
{
    return d->bExitTip;
}

Qh::ExitWay QhBaseUIConfig::exitWay() const
{
    return d->exitWay;
}

QStringList QhBaseUIConfig::connectAddrs() const
{
    return d->connectAddrs;
}

QStringList QhBaseUIConfig::userNames() const
{
    return d->userNames;
}

bool QhBaseUIConfig::isRemberUser() const
{
    return d->bRemberUser;
}

QString QhBaseUIConfig::logPath() const
{
    return d->logPath;
}

QString QhBaseUIConfig::downloadPath() const
{
    return d->downloadPath;
}

void QhBaseUIConfig::setZoomWay(Qh::ZoomWay zoomWay)
{
    d->zoomWay = zoomWay;
}

void QhBaseUIConfig::setCustomZoom(const QString &customZoom)
{
    d->customZoom = customZoom;
}

void QhBaseUIConfig::setCustomZoom(qreal customZoom)
{
    setCustomZoom(QString::number(customZoom));
}

void QhBaseUIConfig::setExitTip(bool bExitTip)
{
    d->bExitTip = bExitTip;
}

void QhBaseUIConfig::setExitWay(Qh::ExitWay exitWay)
{
    d->exitWay = exitWay;
}

void QhBaseUIConfig::setConnectAddrs(const QStringList &connAddrs)
{
    d->connectAddrs = connAddrs;
}

void QhBaseUIConfig::addConnectAddr(const QString &connAddr)
{
    if (d->connectAddrs.contains(connAddr)) {
        d->connectAddrs.removeAll(connAddr);
    }
    d->connectAddrs.insert(0, connAddr);
}

void QhBaseUIConfig::setUserNames(const QStringList &userNames)
{
    d->userNames = userNames;
}

void QhBaseUIConfig::addUserName(const QString &userName)
{
    if (d->userNames.contains(userName)) {
        d->userNames.removeAll(userName);
    }
    d->userNames.insert(0, userName);
}

void QhBaseUIConfig::setRemberUser(bool bRemberUser)
{
    d->bRemberUser = bRemberUser;
}

void QhBaseUIConfig::setLogPath(const QString &logPath)
{
    d->logPath = logPath;
}

void QhBaseUIConfig::setDownloadPath(const QString &downloadPath)
{
    d->downloadPath = downloadPath;
}

bool QhBaseUIConfig::load(const QString &fileName)
{
    d->configPath = fileName;
    if (d->configPath.isEmpty())
        d->configPath = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) + "/uiconfig.json";
    if (d->logPath.isEmpty())
        d->logPath = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) + "/uilogger.ini";
    if (d->downloadPath.isEmpty())
        d->downloadPath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
    return d->readFile(d->configPath);
}

bool QhBaseUIConfig::save()
{
    if (d->configPath.isEmpty())
        return false;

    return d->writeFile(d->configPath);
}

bool QhBaseUIConfig::save(const QString &fileName)
{
    d->configPath = fileName;
    return save();
}

bool QhBaseUIConfig::readConfig(QJsonObject &jsonObject)
{
    Q_UNUSED(jsonObject);
    return false;
}

void QhBaseUIConfig::writeConfig(QJsonObject &jsonObject)
{
    Q_UNUSED(jsonObject);
}
