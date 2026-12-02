#include "qhheaderviewfilter.h"
#include "qhheaderview_p.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QButtonGroup>
#include "qhwidgetutil.h"

QhHeaderViewFilterPrivate::QhHeaderViewFilterPrivate(QhHeaderViewFilter *viewFilter) : headerViewFilter(viewFilter)
{
}

QhHeaderViewFilterPrivate::~QhHeaderViewFilterPrivate()
{
}

void QhHeaderViewFilterPrivate::init(int fType)
{
    this->fType = fType;
    if (fType == QhHeaderViewItem::FT_Custom)
        return;

    lineEdit = nullptr;
    buttonGroup = new QButtonGroup(this);

    auto *ly = new QVBoxLayout(headerViewFilter);
    // content
    scrollArea = new QScrollArea;
    scrollArea->setObjectName("ScrollArea");
    widgetContent = new QWidget;
    widgetContent->setObjectName("WidgetContent");
    layoutContent = new QVBoxLayout(widgetContent);
    layoutContent->setSpacing(12);
    layoutContent->setContentsMargins(0, 0, 0, 0);
    scrollArea->setWidget(widgetContent);
    scrollArea->setWidgetResizable(true);
    switch (fType) {
    case QhHeaderViewItem::FT_Text: {
        lineEdit = new QLineEdit;
        lineEdit->setMinimumHeight(36);
        layoutContent->addWidget(lineEdit);
        break;
    }
    case QhHeaderViewItem::FT_MChoice: {
        buttonGroup->setExclusive(false);
        break;
    }
    default:
        break;
    }

    // bottom
    widgetBottom = new QWidget;
    widgetBottom->setAttribute(Qt::WA_StyledBackground);
    widgetBottom->setObjectName("WidgetBottom");
    auto *lyBottom = new QHBoxLayout(widgetBottom);
    buttonFilter = new QPushButton(tr("过滤"));
    buttonReset = new QPushButton(tr("重置"));
    buttonFilter->setObjectName("ButtonOk");
    buttonReset->setObjectName("ButtonReset");
    lyBottom->addWidget(buttonFilter);
    lyBottom->addWidget(buttonReset);
    lyBottom->addStretch(1);
    lyBottom->setSpacing(12);
    lyBottom->setContentsMargins(0, 0, 0, 0);

    ly->addWidget(scrollArea, 1);
    ly->addWidget(widgetBottom);
    ly->setSpacing(12);
    ly->setContentsMargins(12, 12, 12, 12);

    layoutContent->activate();
    widgetBottom->setStyleSheet("#WidgetBottom{border: none; background: transparent;}");

    connect(buttonFilter, &QPushButton::clicked, this, &QhHeaderViewFilterPrivate::onButtonFilter);
    connect(buttonReset, &QPushButton::clicked, this, &QhHeaderViewFilterPrivate::onButtonReset);
}

void QhHeaderViewFilterPrivate::setButtonData(QAbstractButton *button, const QVariant &data)
{
    if (button)
        button->setProperty("QH_HVFILTER_BTN_DATA", data);
}

QVariant QhHeaderViewFilterPrivate::buttonData(QAbstractButton *button) const
{
    return button ? button->property("QH_HVFILTER_BTN_DATA") : QVariant();
}

void QhHeaderViewFilterPrivate::onButtonFilter()
{
    switch (fType) {
    case QhHeaderViewItem::FT_Text: {
        if (lineEdit->text().isEmpty())
            return;
        break;
    }
    case QhHeaderViewItem::FT_MChoice:
    case QhHeaderViewItem::FT_SChoice: {
        bool bFilter = false;
        auto btns = buttonGroup->buttons();
        for (auto &btn : btns) {
            if (btn->isChecked()) {
                bFilter = true;
                break;
            }
        }
        if (!bFilter)
            return;
        break;
    }
    default:
        break;
    }
    emit headerViewFilter->filterFinished(true);
}

void QhHeaderViewFilterPrivate::onButtonReset()
{
    emit headerViewFilter->filterFinished(false);
}

QhHeaderViewFilter::QhHeaderViewFilter(int ftype, QWidget *parent) :
    QWidget(parent), d(new QhHeaderViewFilterPrivate(this))
{
    d->init(ftype);
}

QhHeaderViewFilter::~QhHeaderViewFilter()
{
}

void QhHeaderViewFilter::setChoiceNames(const QVector<QPair<QString, QVariant> > &names)
{
    auto btns = d->buttonGroup->buttons();
    for (auto &btn : btns) d->buttonGroup->removeButton(btn);

    if (d->fType == QhHeaderViewItem::FT_MChoice || d->fType == QhHeaderViewItem::FT_SChoice)
        QhWidgetUtil::clearLayout(d->layoutContent);

    for (auto &pair : names) {
        QAbstractButton *btn = nullptr;
        switch (d->fType) {
        case QhHeaderViewItem::FT_SChoice: {
            auto *rbtn = new QRadioButton(pair.first);
            rbtn->setCheckable(true);
            btn = rbtn;
            break;
        }
        case QhHeaderViewItem::FT_MChoice: {
            auto *cbtn = new QCheckBox(pair.first);
            cbtn->setCheckable(true);
            btn = cbtn;
            break;
        }
        default:
            break;
        }
        d->setButtonData(btn, pair.second);
        d->buttonGroup->addButton(btn);
        d->layoutContent->addWidget(btn);
    }
}

void QhHeaderViewFilter::updateChoiceNames(const QVector<QPair<QString, QVariant> > &names)
{
    auto btns = d->buttonGroup->buttons();
    for (int i = 0; i < btns.size() && i < names.size(); ++i) {
        btns[i]->setText(names.at(i).first);
    }
}

void QhHeaderViewFilter::setSelectedDatas(const QVector<QVariant> &datas)
{
    auto btns = d->buttonGroup->buttons();
    for (auto &btn : btns) {
        auto data = d->buttonData(btn);
        if (datas.isEmpty())
            btn->setChecked(false);
        else if (datas.contains(data))
            btn->setChecked(true);
        else
            btn->setChecked(false);
    }
}

void QhHeaderViewFilter::setPlaceholderText(const QString &text)
{
    if (d->lineEdit)
        d->lineEdit->setPlaceholderText(text);
}

void QhHeaderViewFilter::setSearchText(const QString &text)
{
    if (d->lineEdit)
        d->lineEdit->setText(text);
}

int QhHeaderViewFilter::fType() const
{
    return d->fType;
}

QString QhHeaderViewFilter::searchText() const
{
    return d->lineEdit ? d->lineEdit->text() : QString();
}

QVector<QVariant> QhHeaderViewFilter::selectedDatas() const
{
    QVector<QVariant> datas;
    auto btns = d->buttonGroup->buttons();
    for (auto &btn : btns) {
        if (btn->isChecked())
            datas.append(d->buttonData(btn));
    }
    return datas;
}
