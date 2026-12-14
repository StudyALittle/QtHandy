#ifndef QHDTWRAPPER_H
#define QHDTWRAPPER_H

/**
 * @file       qhdtwrapper.h
 * @brief 数据类型包装器（Data type wrapper）
 *  包装数据类型，用于判断数据类型是否初始化（设置值）；
 *  使用场景：
 *      判断非指针数据是否初始化;
 *      例如 int n; 的语句，不太好判断n是否初始化值，如果全部使用指针又不太好管理；
 *      使用 QhDTWrapper<int> n, 的isValid()可以判断是否初始化值；
 *
 *  Packaging data type, used to determine whether the data type has been initialized (set value)
 *  Usage scenario:
 *      Determine whether non-pointer data is initialized;
 *      For example, in the statement "int n;", it is difficult to determine whether n has been initialized with a
 * value. If pointers are used exclusively, it becomes unwieldy to manage; The isValid() method of QhDTWrapper<int> n
 * can be used to determine whether the value has been initialized;
 * @author     wmz
 * @date       2026/03/09
 * @history
 */

#include <type_traits>

template <typename T>
class QhDTWrapper
{
public:
    /// @brief Constructor, isValid() return false
    inline QhDTWrapper();
    /// @brief Constructor, set default value, isValid() return true
    inline QhDTWrapper(const T &value);
    inline QhDTWrapper(const QhDTWrapper<T> &that);
    /// @brief Constructor, set default value, isValid() return true
    inline QhDTWrapper(T &&value);
    inline QhDTWrapper(QhDTWrapper<T> &&that);
    /// @brief Destructor
    inline ~QhDTWrapper();

    /// @brief return value
    inline T &value()
    {
        return _value;
    }
    inline const T &value() const
    {
        return _value;
    }

    /// @brief Is the data valid;
    /// setValue() returns true
    inline bool isValid() const
    {
        return _bValid;
    }

    /// @brief set value
    inline void setValue(const T &value);
    inline void setValue(T &&value);
    inline void setValue(const QhDTWrapper<T> &that);
    inline void setValue(QhDTWrapper<T> &&that);

    /// @brief Clear data, isValid() return false.
    /// if it is a pointer, value() return nullptr
    inline void clear();

    /// @brief Overloaded
    QhDTWrapper<T> &operator=(const T &value);
    QhDTWrapper<T> &operator=(T &&value);

    /// @brief Overloaded
    QhDTWrapper<T> &operator=(const QhDTWrapper<T> &that);
    QhDTWrapper<T> &operator=(QhDTWrapper<T> &&that);

    /// @brief Overloaded, example: QhDTWrapper<int> n; n();
    T &operator()()
    {
        return _value;
    }
    const T &operator()() const
    {
        return _value;
    }

private:
#if 0
    // ptr
    template <typename U = T>
    typename std::enable_if<std::is_pointer<U>::value>::type initValue(U &val)
    {
        val = nullptr;
    }

    // not ptr
    template <typename U = T>
    typename std::enable_if<!std::is_pointer<U>::value>::type initValue(U &)
    {
    }
#endif

    // ptr
    template <typename U = T>
    typename std::enable_if<std::is_pointer<U>::value>::type delValue(U &val)
    {
        if (val) {
            delete val;
            val = nullptr;
        }
    }

    // not ptr
    template <typename U = T>
    typename std::enable_if<!std::is_pointer<U>::value>::type delValue(U &)
    {
    }

    // ptr
    template <typename U = T>
    typename std::enable_if<std::is_pointer<U>::value>::type copyValue(const U &thatValue);

    template <typename U = T>
    typename std::enable_if<std::is_pointer<U>::value>::type moveValue(U &&thatValue);

    // not nullptr
    template <typename U = T>
    typename std::enable_if<!std::is_pointer<U>::value>::type copyValue(const U &thatValue)
    {
        _value = thatValue;
    }

    template <typename U = T>
    typename std::enable_if<!std::is_pointer<U>::value>::type moveValue(U &&thatValue)
    {
        _value = std::move(thatValue);
    }

    bool _bValid;
    T _value{};
};

template <typename T>
inline QhDTWrapper<T>::QhDTWrapper() : _bValid(false)
{
    // initValue(_value);
}

template <typename T>
inline QhDTWrapper<T>::QhDTWrapper(const T &value)
{
    // initValue(_value);
    setValue(value);
}

template <typename T>
inline QhDTWrapper<T>::QhDTWrapper(const QhDTWrapper<T> &that)
{
    // initValue(_value);
    setValue(that);
}

template <typename T>
inline QhDTWrapper<T>::QhDTWrapper(T &&value)
{
    // initValue(_value);
    setValue(std::move(value));
}

template <typename T>
inline QhDTWrapper<T>::QhDTWrapper(QhDTWrapper<T> &&that)
{
    // initValue(_value);
    setValue(std::move(that));
}

template <typename T>
inline QhDTWrapper<T>::~QhDTWrapper()
{
    clear();
}

template <typename T>
inline void QhDTWrapper<T>::setValue(const T &value)
{
    copyValue(value);
    _bValid = true;
}

template <typename T>
inline void QhDTWrapper<T>::setValue(T &&value)
{
    moveValue(std::move(value));
    _bValid = true;
}

template <typename T>
inline void QhDTWrapper<T>::setValue(const QhDTWrapper<T> &that)
{
    if (&that == this)
        return;

    setValue(that._value);
    _bValid = that._bValid;
}

template <typename T>
inline void QhDTWrapper<T>::setValue(QhDTWrapper<T> &&that)
{
    if (this == &that)
        return;

    // move
    _bValid = that._bValid;
    moveValue(std::move(that._value));

    // reset
    that._bValid = false;
    initValue(that._value);
}

template <typename T>
inline void QhDTWrapper<T>::clear()
{
    _bValid = false;
    delValue(_value);
}

template <typename T>
QhDTWrapper<T> &QhDTWrapper<T>::operator=(const T &value)
{
    setValue(value);
    return *this;
}

template <typename T>
QhDTWrapper<T> &QhDTWrapper<T>::operator=(T &&value)
{
    setValue(std::move(value));
    return *this;
}

template <typename T>
QhDTWrapper<T> &QhDTWrapper<T>::operator=(const QhDTWrapper<T> &that)
{
    setValue(that);
    return *this;
}

template <typename T>
QhDTWrapper<T> &QhDTWrapper<T>::operator=(QhDTWrapper<T> &&that)
{
    setValue(std::move(that));
    return *this;
}

template <typename T>
template <typename U>
typename std::enable_if<std::is_pointer<U>::value>::type QhDTWrapper<T>::copyValue(const U &thatValue)
{
    using Element = typename std::remove_pointer<U>::type;
#if 0
    delValue(_value);
    if (thatValue) {
        _value = new typename std::remove_pointer<U>::type();
        *_value = *thatValue;
    }
#else
    Element *newValue = nullptr;
    if (thatValue) {
        newValue = new Element(*thatValue);
    }
    delValue(_value);
    _value = newValue;
#endif
}

template <typename T>
template <typename U>
typename std::enable_if<std::is_pointer<U>::value>::type QhDTWrapper<T>::moveValue(U &&thatValue)
{
    delValue(_value);
    if (thatValue) {
        _value = thatValue;
        thatValue = nullptr;
    }
}

#endif // QHDTWRAPPER_H
