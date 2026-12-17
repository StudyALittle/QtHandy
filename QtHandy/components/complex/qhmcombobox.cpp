#include "qhmcombobox.h"
#include "qhmcombobox_p.h"
#include <QCheckBox>
#include <QGuiApplication>
#include <QStyleHints>
#include <QMouseEvent>
#include <QTimer>
#include <QApplication>

QhMComboBox::QhMComboBox(QWidget *parent) : QhComboBox(parent), d(new QhMComboBoxPrivate(this))
{
    d->init();
}

QhMComboBox::~QhMComboBox()
{
}

void QhMComboBox::addItem(const QString &text, const QVariant &userData)
{
    d->listWidget->item(0)->setHidden(d->items.size() < d->showSearchEditCount);
    d->items.append({text, userData});
    d->addShowItem(text, userData);
}

void QhMComboBox::addItems(const QStringList &texts)
{
    for (auto &text : texts) {
        addItem(text);
    }
}

void QhMComboBox::setSelects(const QStringList &texts)
{
    d->selectItemNames = texts;
    for (auto &checkBox : d->checkBoxs) {
        checkBox->blockSignals(true);
        if (d->selectItemNames.contains(checkBox->text()))
            checkBox->setChecked(true);
        else
            checkBox->setChecked(false);
        checkBox->blockSignals(false);
    }
    d->updateShowText();
}

QStringList QhMComboBox::selectTexts() const
{
    return d->selectItemNames;
}

QList<QVariant> QhMComboBox::selectDatas() const
{
    return d->selectItemDatas;
}

int QhMComboBox::getFirstItemHeight() const
{
    return d->firstItemHeight;
}

void QhMComboBox::setFirstItemHeight(int height)
{
    if (d->firstItemHeight == height)
        return;

    d->firstItemHeight = height;
    if (d->listWidget && d->listWidget->count() > 0) {
        auto *item = d->listWidget->item(0);
        int width = item->sizeHint().width();
        if (width < 0)
            width = 0;
        // qDebug() << "setFirstItemHeight: " << item->sizeHint().width() << " ," << height;
        item->setSizeHint(QSize(width, height));
    }
    emit pFirstItemHeightChanged();
}

void QhMComboBox::hidePopup()
{
    this->view()->scrollTo(this->model()->index(0, 0));
    d->lineEditSearch->clear();
    if (d->eTimer.isValid())
        d->eTimer.restart();
    else
        d->eTimer.start();
    QhComboBox::hidePopup();
}

void QhMComboBox::showPopup()
{
    QhComboBox::showPopup();
}

bool QhMComboBox::isExistOptions()
{
    return selectTexts().size() > 0;
}

void QhMComboBox::clearOptions()
{
    setSelects({});
}

void QhMComboBox::mousePressEvent(QMouseEvent *e)
{
    if (this->cleardOptions(e))
        return;

    if (e->button() != Qt::LeftButton || !testShowPopup(e->type(), e->pos())) {
        e->ignore();
    }
}

bool QhMComboBox::testShowPopup(QEvent::Type type, const QPoint &pos)
{
    QStyleOptionComboBox opt;
    this->initStyleOption(&opt);
    QStyle::SubControl sc = this->style()->hitTestComplexControl(QStyle::CC_ComboBox, &opt, pos, this);
    if (!(sc == QStyle::SC_None && type == QEvent::MouseButtonRelease) && !this->view()->isVisible() &&
        d->eTimer.hasExpired(QApplication::doubleClickInterval())) {
        this->showPopup();
        return true;
    }
    return false;
}

QhMComboBoxPrivate::QhMComboBoxPrivate(QhMComboBox *pbox) : mComboBox(pbox)
{
}

QhMComboBoxPrivate::~QhMComboBoxPrivate()
{
}

void QhMComboBoxPrivate::init()
{
    lineEditText = new QhLineEdit;
    lineEditText->setObjectName("lineEditText");
    lineEditText->setReadOnly(true);
    lineEditText->installEventFilter(this);
    mComboBox->setLineEdit(lineEditText);

    listWidget = new QListWidget(mComboBox);

    lineEditSearch = new QhLineEdit;
    lineEditSearch->setPlaceholderText(tr("搜索文本"));
    lineEditSearch->setClearButtonEnabled(true);

    // 解决中文无法输入问题
    connect(lineEditSearch, &QhLineEdit::focusIn, this, [this]() {
        lineEditSearch->setFocus();
        lineEditSearch->activateWindow();
    });
    connect(lineEditSearch, &QLineEdit::textChanged, this, &QhMComboBoxPrivate::onTextChanged);

    auto *serarchItem = new QListWidgetItem;
    serarchItem->setFlags(serarchItem->flags() & ~Qt::ItemIsSelectable);
    serarchItem->setSizeHint(QSize(serarchItem->sizeHint().width(), firstItemHeight));
    listWidget->addItem(serarchItem);
    listWidget->setItemWidget(serarchItem, lineEditSearch);

    mComboBox->setModel(listWidget->model());
    mComboBox->setView(listWidget);

    mComboBox->setMaxVisibleItems(10);
}

bool QhMComboBoxPrivate::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == lineEditText && !QGuiApplication::styleHints()->setFocusOnTouchRelease() &&
        event->type() == QEvent::MouseButtonPress) {
        auto *me = static_cast<QMouseEvent *>(event);
        if (me->button() == Qt::LeftButton) {
            mComboBox->testShowPopup(me->type(), me->pos());
        }
    }
    return QObject::eventFilter(obj, event);
}

void QhMComboBoxPrivate::clearItems()
{
    int count = listWidget->count();
    for (int n = 1; n < count; ++n) {
        auto *item = listWidget->item(1);
        listWidget->removeItemWidget(item);
        delete listWidget->takeItem(1);
    }
    checkBoxs.clear();
}

void QhMComboBoxPrivate::setShowItems(const QList<QPair<QString, QVariant> > &items)
{
    for (auto &item : items) {
        addShowItem(item.first, item.second);
    }
}

void QhMComboBoxPrivate::addShowItem(const QString &text, const QVariant &userData)
{
    auto *item = new QListWidgetItem;
    item->setData(Qt::UserRole, userData);
    item->setFlags(item->flags() & ~Qt::ItemIsSelectable);

    auto *checkBox = new QhCheckBox(text);
    checkBox->setSelectOutsideText(true);

    QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    sizePolicy.setHorizontalStretch(0);
    sizePolicy.setVerticalStretch(0);
    sizePolicy.setHeightForWidth(checkBox->sizePolicy().hasHeightForWidth());
    checkBox->setSizePolicy(sizePolicy);

    if (selectItemNames.contains(text))
        checkBox->setChecked(true);

    connect(checkBox, &QCheckBox::stateChanged, this, &QhMComboBoxPrivate::onItemStateChanged);

    listWidget->addItem(item);
    listWidget->setItemWidget(item, checkBox);
    checkBoxs.append(checkBox);
}

void QhMComboBoxPrivate::updateShowText()
{
    auto findCheckBox = [this](const QString &name) -> QhCheckBox * {
        for (auto &cbox : checkBoxs) {
            if (cbox->text() == name) {
                return cbox;
            }
        }
        return nullptr;
    };

    auto oldSelects = selectItemNames;
    selectItemNames.clear();
    selectItemDatas.clear();
    for (auto &item : items) {
        auto *cbox = findCheckBox(item.first);
        if (!cbox) {
            if (oldSelects.contains(item.first)) {
                selectItemNames.append(item.first);
                selectItemDatas.append(item.second);
            }
        } else if (cbox->isChecked()) {
            selectItemNames.append(cbox->text());
            selectItemDatas.append(item.second);
        }
    }
    lineEditText->setText(selectItemNames.join(showSeparator));
}

void QhMComboBoxPrivate::onItemStateChanged(int state)
{
    Q_UNUSED(state)

    updateShowText();
}

void QhMComboBoxPrivate::onTextChanged(const QString &text)
{
    clearItems();
    if (text.isEmpty()) {
        setShowItems(items);
        return;
    }

    QList<QPair<QString, QVariant> > showItems;
    for (auto &item : items) {
        if (item.first.contains(text)) {
            showItems.append(item);
        }
    }
    setShowItems(showItems);
}
