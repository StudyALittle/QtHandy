#ifndef QHMACRO_H
#define QHMACRO_H

#include <QObject>
#include <QSharedPointer>
#include <QList>

#define Q_PRIVATE_VARIABLE(Class)     \
private:                              \
    QScopedPointer<Class##Private> d; \
    Q_DISABLE_COPY(Class)             \
    friend class Class##Private;

#define Q_PROPERTY_EX(TYPE, M)                                          \
    Q_PROPERTY(TYPE p##M READ get##M WRITE set##M NOTIFY p##M##Changed) \
public:                                                                 \
    Q_SIGNAL void p##M##Changed();

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// delete object
#define QH_DELETE_OBJECT(Obj) \
    if (Obj) {                \
        delete Obj;           \
        Obj = nullptr;        \
    }

// Window and LINUX, the same code
#if defined(Q_OS_WIN) || defined(Q_OS_LINUX)
#define WIN_UNIX_SAMECODE(WinAndUnixSrc, QtherSrc) WinAndUnixSrc
#else
#define WIN_UNIX_SAMECODE(WinAndUnixSrc, QtherSrc) QtherSrc
#endif

// Window and MAC, the same code
#if defined(Q_OS_WIN) || defined(Q_OS_MAC)
#define WIN_MAC_SAMECODE(WinAndMacSrc, QtherSrc) WinAndMacSrc
#else
#define WIN_MAC_SAMECODE(WinAndMacSrc, QtherSrc) QtherSrc
#endif

// LINUX and MAC, the same code
#if defined(Q_OS_LINUX) || defined(Q_OS_MAC)
#define UNIX_MAC_SAMECODE(UnixAndMacSrc, QtherSrc) UnixAndMacSrc
#else
#define UNIX_MAC_SAMECODE(UnixAndMacSrc, QtherSrc) QtherSrc
#endif

#define QH_STRUCT_DEFINE(Struct, Fields)    \
    struct Struct {                         \
        using Ptr = QSharedPointer<Struct>; \
        Fields                              \
    };                                      \
    Q_DECLARE_METATYPE(Struct)              \
    using Struct##List = QList<Struct::Ptr>;

/// QT兼容定义

#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
#define QEnterEventParam QEvent
#else
#define QEnterEventParam QEnterEvent
#endif

#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
#define Qt_SkipEmptyParts QString::SkipEmptyParts
#else
#define Qt_SkipEmptyParts Qt::SkipEmptyParts
#endif

#endif // QHMACRO_H
