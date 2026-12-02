#ifndef QHDTIDRECORD_H
#define QHDTIDRECORD_H

/**
 * @file       qhdataidrecord.h
 * @brief      数据ID记录
 *
 * @author     wmz
 * @date       2026/10/23
 * @history
 */

#include <QMap>
#include <QVariant>

template <class T>
class QhDTIdRecord
{
public:
    QhDTIdRecord()
    {
    }

    void addIDData(const T &id, const QVariant &customData = QVariant())
    {
        m_ids.insert(id, customData);
    }

    QVariant getIDData(const T &id) const
    {
        return m_ids.value(id);
    }

    QVariant takeIDData(const T &id)
    {
        return m_ids.take(id);
    }

    bool existIDData(const T &id) const
    {
        return m_ids.contains(id);
    }

private:
    /// @brief key: id; value: custom data
    QMap<T, QVariant> m_ids;
};

#endif // QHDTIDRECORD_H
