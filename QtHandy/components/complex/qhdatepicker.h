#ifndef QHDATEPICKER_H
#define QHDATEPICKER_H

/**
 * @file       Qhdatepicker.h
 * @brief      date picker
 *
 * @author     wmz
 * @date       2026/02/26
 * @history
 */

#include <QDate>
#include <qhfloating.h>
#include "QH_global.h"

class QhDatePickerPrivate;

class QTHANDY_EXPORT QhDatePicker: public QhFloating
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhDatePicker)

public:
    struct TNames
    {
        QString year = tr("年");
        QString month = tr("月");
        QString day = tr("日");

        struct Week
        {
            QString monday = tr("一");
            QString tuesday = tr("二");
            QString wednesday = tr("三");
            QString thursday = tr("四");
            QString friday = tr("五");
            QString saturday = tr("六");
            QString sunday = tr("日");
        };
        Week week;
    };

    typedef QPair<QDate, QDate> DRange;

    QhDatePicker(bool bRange = false, QWidget *parent = nullptr);
    ~QhDatePicker();

    static TNames &tnames();

    QDate date() const;
    DRange dateRange() const;

    void setDate(const QDate &date);
    void setDate(const DRange &dateRange);

signals:
    void dated(const QDate &date);
    void dateRanged(const QPair<QDate, QDate> &dateRange);

protected:
    friend class QhDateTimePickerPrivate;
    QhDatePicker(bool bBase, bool bRange, QWidget *parent = nullptr);
};

#endif // QHDATEPICKER_H
