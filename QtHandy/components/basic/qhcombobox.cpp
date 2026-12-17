#include "qhcombobox.h"
#include "qhcombobox_p.h"
#include <QListView>
#include <QMouseEvent>
#include "qhwidgetutil.h"

QhComboBox::QhComboBox(QWidget *parent) : QComboBox(parent), d(new QhComboBoxPrivate(this))
{
    // this->setMouseTracking(true);
    this->setView(new QListView());
}

QhComboBox::QhComboBox(bool bModifyByWheel, QWidget *parent) : QComboBox(parent), d(new QhComboBoxPrivate(this))
{
    // this->setMouseTracking(true);
    setModifyByWheel(bModifyByWheel);
}

QhComboBox::~QhComboBox()
{
}

bool QhComboBox::isModifyByWheel() const
{
    return d->bModifyByWheel;
}

bool QhComboBox::isClearable() const
{
    return d->bClearable;
}

void QhComboBox::setModifyByWheel(bool b)
{
    d->bModifyByWheel = b;
}

void QhComboBox::setClearable(bool b)
{
    d->bClearable = b;
    if (b) {
        this->setMouseTracking(true);
    }
}

void QhComboBox::clearItems()
{
    while (this->count()) {
        this->removeItem(0);
    }
}

void QhComboBox::wheelEvent(QWheelEvent *e)
{
    if (d->bModifyByWheel)
        QComboBox::wheelEvent(e);
}

void QhComboBox::mouseMoveEvent(QMouseEvent *e)
{
    if (d->bClearable && isExistOptions()) {
        QStyleOptionComboBox opt;
        this->initStyleOption(&opt);
        QStyle::SubControl sc = this->style()->hitTestComplexControl(QStyle::CC_ComboBox, &opt, e->pos(), this);
        if (!(sc == QStyle::SC_None && e->type() == QEvent::MouseButtonRelease) && sc == QStyle::SC_ComboBoxArrow &&
            /*!this->isEditable() &&*/ !this->view()->isVisible()) {
            // 修改图标样式
            setClearStatus();
            QComboBox::mouseMoveEvent(e);
            return;
        }
    }
    clearStatus();
    QComboBox::mouseMoveEvent(e);
}

void QhComboBox::mousePressEvent(QMouseEvent *e)
{
    if (cleardOptions(e))
        return;
    QComboBox::mousePressEvent(e);
}

void QhComboBox::leaveEvent(QEvent *e)
{
    clearStatus();
    QComboBox::leaveEvent(e);
}

bool QhComboBox::cleardOptions(QMouseEvent *e)
{
    if (d->bClearable && isExistOptions()) {
        QStyleOptionComboBox opt;
        this->initStyleOption(&opt);
        QStyle::SubControl sc = this->style()->hitTestComplexControl(QStyle::CC_ComboBox, &opt, e->pos(), this);
        if (e->button() == Qt::LeftButton && !(sc == QStyle::SC_None && e->type() == QEvent::MouseButtonRelease) &&
            sc == QStyle::SC_ComboBoxArrow && /*!this->isEditable() &&*/ !this->view()->isVisible()) {
            // 清除选择内容
            clearOptions();
            e->ignore();
            clearStatus();
            return true;
        }
    }
    return false;
}

void QhComboBox::clearStatus()
{
    if (this->property("status").toString() == "needclear") {
        this->setProperty("status", "");
        QhWidgetUtil::updateQssStyle(this);
    }
}

void QhComboBox::setClearStatus()
{
    if (this->property("status").toString().isEmpty()) {
        this->setProperty("status", "needclear");
        QhWidgetUtil::updateQssStyle(this);
    }
}

bool QhComboBox::isExistOptions()
{
    return this->currentIndex() >= 0;
}

void QhComboBox::clearOptions()
{
    this->setCurrentIndex(-1);
}

QhComboBoxPrivate::QhComboBoxPrivate(QhComboBox *comboBox) : comboBox(comboBox)
{
}

QhComboBoxPrivate::~QhComboBoxPrivate()
{
}
