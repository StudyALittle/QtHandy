#include "qhpaging.h"
#include "qhpaging_p.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStandardPaths>
#include <QApplication>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDir>

QhPaging::QhPaging(QWidget *parent) : QWidget(parent), d(new QhPagingPrivate(this))
{
    d->init();
}

QhPaging::QhPaging(Qt::Alignment align, QWidget *parent) : QWidget(parent), d(new QhPagingPrivate(this))
{
    d->init(align);
}

QhPaging::~QhPaging()
{
}

void QhPaging::setPageCode(const QString &code)
{
    d->pageCode = code;

    int size = QhPagingSizeManage::instance()->get(code);
    if (size > 0)
        setPageSize(size);
}

QList<QPair<int, QString> > QhPaging::pageSizeList()
{
    return d->pageSizeList;
}

int QhPaging::totalNumber()
{
    return d->nTotalNumber;
}

int QhPaging::totalPage()
{
    return d->nTotalPage;
}

int QhPaging::pageSize()
{
    return d->nPageSize;
}

int QhPaging::pageIndex()
{
    return d->nPageIndex;
}

int QhPaging::getButtonPageMinWidth()
{
    return d->nButtonPageMinWidth;
}

int QhPaging::getButtonFixedSize() const
{
    return d->nButtonFixedSize;
}

int QhPaging::getButtonPageFixedHeight() const
{
    return d->nButtonPageFixedHeight;
}

void QhPaging::setPageSizeList(const QList<QPair<int, QString> > &lists)
{
    int oldIndex = d->comboxPageSize->currentIndex();
    int oldPageSize = (oldIndex >= 0 && oldIndex < d->pageSizeList.size()) ? d->pageSizeList.at(oldIndex).first : -1;

    d->pageSizeList = lists;
    d->comboxPageSize->clearItems();

    int newIndex = 0;
    QStringList labels;
    for (int n = 0; n < lists.size(); ++n) {
        auto item = lists.at(n);
        if (oldPageSize == item.first)
            newIndex = n;
        labels.append(item.second);
    }
    d->comboxPageSize->addItems(labels);
    d->comboxPageSize->setCurrentIndex(newIndex);
}

void QhPaging::setTotalNumber(int n)
{
    d->nTotalNumber = n;
    d->labelTotalNumber->setText(QString::number(d->nTotalNumber));

    int totalPage = d->nTotalNumber / pageSize();
    if (d->nTotalNumber % pageSize())
        ++totalPage;

    if (totalPage <= 0)
        totalPage = 1;

    setTotalPage(totalPage);

    // 选中第一页，上一页按钮禁用
    // 选中最后一页，下一页按钮禁用
    d->pushButtonPrePage->setEnabled(d->nPageIndex > 1);
    d->pushButtonNextPage->setEnabled(d->nPageIndex < totalPage);
}

void QhPaging::setTotalPage(int n)
{
    d->nTotalPage = n;
    d->resetPage();
}

void QhPaging::setPageSize(int n)
{
    d->nPageSize = n;
    for (int i = 0; i < d->pageSizeList.size(); ++i) {
        if (d->pageSizeList.at(i).first == n) {
            d->comboxPageSize->setCurrentIndex(i);
            break;
        }
    }
    QhPagingSizeManage::instance()->set(d->pageCode, n);
    setTotalNumber(d->nTotalNumber);
}

void QhPaging::setPageIndex(int n)
{
    d->toPageIndex(n);
}

void QhPaging::setButtonPageMinWidth(int width)
{
    d->nButtonPageMinWidth = width;
    for (int n = 0; n < d->nMaxPageChooseSize; ++n) {
        auto *btn = d->buttonPages[n];
        d->setButtonNumber(btn, n + 1);
    }
}

void QhPaging::setButtonPageFixedHeight(int h)
{
    d->nButtonPageFixedHeight = h;
    for (int n = 0; n < d->nMaxPageChooseSize; ++n) {
        auto *btn = d->buttonPages[n];
        btn->setFixedHeight(h);
    }
}

void QhPaging::setButtonFixedSize(int size)
{
    d->buttonMoreBegin->setFixedSize(QSize(size, size));
    d->buttonMoreEnd->setFixedSize(QSize(size, size));
    d->pushButtonPrePage->setFixedSize(QSize(size, size));
    d->pushButtonNextPage->setFixedSize(QSize(size, size));
}

QHBoxLayout *QhPaging::layoutTotal() const
{
    return d->layoutTotal;
}

QHBoxLayout *QhPaging::layoutPageJump() const
{
    return d->layoutPageJump;
}

QhLineEdit *QhPaging::lineEditPageJump() const
{
    return d->lineEditPageJump;
}

void QhPaging::setLabelTotalVisible(bool b)
{
    d->labelTotalBegin->setVisible(b);
    d->labelTotalNumber->setVisible(b);
    d->labelTotalEnd->setVisible(b);
}

void QhPaging::setPageJumpVisible(bool b)
{
    d->bLineEditPageJump = b;
    d->lineEditPageJump->setVisible(b);
    d->labelPageJumpBegin->setVisible(b);
    d->labelPageJumpEnd->setVisible(b);
}

void QhPaging::setPageSizeBoxVisible(bool b)
{
    d->comboxPageSize->setVisible(b);
}

QhPagingPrivate::QhPagingPrivate(QhPaging *p) : p(p)
{
}

QhPagingPrivate::~QhPagingPrivate()
{
}

void QhPagingPrivate::init(Qt::Alignment align)
{
    p->setAttribute(Qt::WA_StyledBackground);

    initWidgets(align);

    connect(buttonMoreBegin, &QPushButton::clicked, this, &QhPagingPrivate::onPageIndexMoreClicked);
    connect(buttonMoreEnd, &QPushButton::clicked, this, &QhPagingPrivate::onPageIndexMoreClicked);
    connect(pushButtonPrePage, &QPushButton::clicked, this, &QhPagingPrivate::onToPrePage);
    connect(pushButtonNextPage, &QPushButton::clicked, this, &QhPagingPrivate::onToNextPage);
    // connect(pushButtonToPage, &QPushButton::clicked, this, &QhPagingPrivate::onToJumpPage);
    connect(lineEditPageJump, &QLineEdit::returnPressed, this, &QhPagingPrivate::onToJumpPage);
    connect(
        comboxPageSize, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QhPagingPrivate::onPageSizeChanged);

    QList<QPair<int, QString> > pageList;
    pageList.append({5, tr("5 条/页")});
    pageList.append({10, tr("10 条/页")});
    pageList.append({20, tr("20 条/页")});
    pageList.append({50, tr("50 条/页")});
    pageList.append({100, tr("100 条/页")});
    pageList.append({200, tr("200 条/页")});
    p->setPageSizeList(pageList);
    p->setPageSize(20);

    p->setTotalNumber(0);
    toPageIndex(1);

    p->setButtonPageMinWidth(nButtonPageMinWidth);
}

void QhPagingPrivate::initWidgets(Qt::Alignment align)
{
    /// [Total of 10 data entries] [<][1][...][4][5][6][7][8][...][100] jump[ 10 ]page[jump] [ 5count/page V ]

    labelTotalBegin = new QhLabel(tr("共"));
    labelTotalEnd = new QhLabel(tr("条"));

    labelTotalNumber = new QhLabel;       // Total number of data entries
    lineEditPageJump = new QhLineEdit;    // Page redirection lineEdit
    comboxPageSize = new QhComboBox;      // Page number switch combo box
    buttonMoreBegin = new QPushButton;    // begin more button, "..."
    buttonMoreEnd = new QPushButton;      // end more button, "..."
    pushButtonPrePage = new QPushButton;  // previous Page, "<"
    pushButtonNextPage = new QPushButton; // next page, ">"
    // pushButtonToPage = new QPushButton;         // Page jump button

    labelTotalBegin->setObjectName("LabelTotalBegin");
    labelTotalEnd->setObjectName("LabelTotalEnd");
    labelTotalNumber->setObjectName("LabelTotalNumber");
    pushButtonPrePage->setObjectName("ButtonPrePage");
    pushButtonNextPage->setObjectName("ButtonNextPage");
    buttonMoreBegin->setObjectName("ButtonMoreBegin");
    buttonMoreEnd->setObjectName("ButtonMoreEnd");
    // pushButtonToPage->setObjectName("ButtonToPage");

    buttonMoreBegin->setMaximumWidth(42);
    buttonMoreEnd->setMaximumWidth(42);

    lineEditPageJump->setMaximumWidth(60);

    buttonPages.resize(nMaxPageChooseSize); // page button, "1,2,3,4,5,6"
    for (int n = 0; n < nMaxPageChooseSize; ++n) {
        auto *btn = new QPushButton;
        if (n == 0)
            btn->setText("1");
        btn->setObjectName("ButtonIndex");
        btn->setCheckable(true);
        // btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        connect(btn, &QPushButton::clicked, this, [this, btn]() {
            if (!buttonPageIndexs.contains(btn))
                return;

            toPageIndex(buttonPageIndexs[btn]);
        });

        buttonPages[n] = btn;
        buttonGroup.addButton(btn);
    }

    // layout
    auto *ly = new QHBoxLayout(p);

    layoutTotal = new QHBoxLayout;
    layoutTotal->addWidget(labelTotalBegin);
    layoutTotal->addWidget(labelTotalNumber);
    layoutTotal->addWidget(labelTotalEnd);
    layoutTotal->setContentsMargins(0, 0, 0, 0);
    layoutTotal->setSpacing(6);

    // page buttons
    auto *lyPages = new QHBoxLayout;
    lyPages->addWidget(pushButtonPrePage);
    lyPages->addWidget(buttonPages.first());
    lyPages->addWidget(buttonMoreBegin);
    for (int n = 1; n < nMaxPageChooseSize - 1; ++n) {
        lyPages->addWidget(buttonPages[n]);
    }
    lyPages->addWidget(buttonMoreEnd);
    lyPages->addWidget(buttonPages.last());
    lyPages->addWidget(pushButtonNextPage);
    lyPages->setContentsMargins(0, 0, 0, 0);
    lyPages->setSpacing(6);

    // jump
    layoutPageJump = new QHBoxLayout;
    labelPageJumpBegin = new QhLabel(tr("跳转到"));
    labelPageJumpEnd = new QhLabel(tr("页"));
    layoutPageJump->addWidget(labelPageJumpBegin);
    layoutPageJump->addWidget(lineEditPageJump);
    layoutPageJump->addWidget(labelPageJumpEnd);
    layoutPageJump->setContentsMargins(0, 0, 0, 0);
    layoutPageJump->setSpacing(2);

    if (align == Qt::AlignRight || align == Qt::AlignHCenter)
        ly->addStretch(1);
    ly->addLayout(layoutTotal);
    ly->addLayout(lyPages);
    ly->addLayout(layoutPageJump);
    ly->addWidget(comboxPageSize);
    if (align == Qt::AlignLeft || align == Qt::AlignHCenter)
        ly->addStretch(1);
    ly->setContentsMargins(0, 0, 0, 0);
    ly->setSpacing(10);
}

void QhPagingPrivate::setButtonNumber(QPushButton *btn, int num)
{
    btn->setText(QString::number(num));
    buttonPageIndexs[btn] = num;

    int fixedWeight = nButtonPageMinWidth;
    QString calcText;
    if (num <= 99) {
        if (btn->width() != fixedWeight)
            btn->setFixedWidth(fixedWeight);
        return;
    } else if (num <= 999) {
        calcText = "999";
    } else if (num <= 9999) {
        calcText = "9999";
    } else if (num <= 99999) {
        calcText = "99999";
    } else if (num <= 999999) {
        calcText = "999999";
    } else if (num <= 9999999) {
        calcText = "9999999";
    } else if (num <= 99999999) {
        calcText = "99999999";
    } else if (num <= 999999999) {
        calcText = "999999999";
    } else {
        calcText = "9999999999";
    }

    QFontMetrics fm(btn->font());
    fixedWeight = fm.horizontalAdvance(calcText) + 8 * 2;

    if (btn->width() != fixedWeight)
        btn->setFixedWidth(fixedWeight);
}

void QhPagingPrivate::onPageSizeChanged(int index)
{
    if (index < 0 || index >= pageSizeList.size())
        return;

    int pageSize = pageSizeList.at(index).first;
    if (pageSize == nPageSize)
        return;

    nPageSize = pageSize;
    QhPagingSizeManage::instance()->set(pageCode, pageSize);
    emit p->pageSizeChanged(pageSize);
}

void QhPagingPrivate::onToPrePage()
{
    toPageIndex(nPageIndex - 1);
}

void QhPagingPrivate::onToNextPage()
{
    toPageIndex(nPageIndex + 1);
}

void QhPagingPrivate::onToJumpPage()
{
    if (lineEditPageJump->text().isEmpty())
        return;

    toPageIndex(lineEditPageJump->text().toInt());
}

void QhPagingPrivate::resetPage()
{
    if (nTotalPage <= nMaxPageChooseSize) {
        // 页面数量小于最大展示页码
        buttonMoreBegin->setVisible(false);
        buttonMoreEnd->setVisible(false);

        for (int n = 0; n < nMaxPageChooseSize; ++n) {
            auto *btn = buttonPages[n];
            if (n < nTotalPage) {
                btn->setVisible(true);
                setButtonNumber(btn, n + 1);

                if (nPageIndex == n + 1)
                    btn->setChecked(true);
            } else {
                btn->setVisible(false);
            }
        }
    } else {
        // 页面数量大于最大展示页码
        // int halfNum = (maxPageChooseSize - 2) / 2;
        // bool bMoreLeft = (pageIndex - halfNum - 1) > 1;
        // bool bMoreRight = (pageIndex + halfNum + 1) < totalPage;
        int halfNum = nMaxPageChooseSize / 2;
        bool bMoreLeft = nPageIndex - 1 > halfNum;
        bool bMoreRight = nTotalPage - nPageIndex > halfNum;

        // 显示全部页面切换按钮
        foreach (auto *btn, buttonPages) {
            btn->setVisible(true);
        }

        setButtonNumber(buttonPages.first(), 1);
        setButtonNumber(buttonPages.last(), nTotalPage);

        if (bMoreLeft && bMoreRight) {
            buttonMoreBegin->setVisible(true);
            buttonMoreEnd->setVisible(true);

            // 选中按钮在中间
            for (int n = 0; n < halfNum; ++n) {
                if (n == 0) {
                    auto *btn = buttonPages[halfNum];
                    setButtonNumber(btn, nPageIndex);
                    btn->setChecked(true);
                } else {
                    auto *btnPre = buttonPages[halfNum - n];
                    setButtonNumber(btnPre, nPageIndex - n);

                    auto *btnNext = buttonPages[halfNum + n];
                    setButtonNumber(btnNext, nPageIndex + n);
                }
            }
        } else if (bMoreLeft) {
            buttonMoreBegin->setVisible(true);
            buttonMoreEnd->setVisible(false);

            // 右边不显示更多
            for (int n = nMaxPageChooseSize - 1, m = 0; n > 0; --n, ++m) {
                auto *btn = buttonPages[n];
                int pageIndex = nTotalPage - m;
                setButtonNumber(btn, pageIndex);

                if (pageIndex == nPageIndex)
                    btn->setChecked(true);
            }
        } else if (bMoreRight) {
            buttonMoreBegin->setVisible(false);
            buttonMoreEnd->setVisible(true);

            // 左边不显示更多
            for (int n = 0; n < nMaxPageChooseSize - 1; ++n) {
                auto *btn = buttonPages[n];
                int pageIndex = 1 + n;
                setButtonNumber(btn, pageIndex);

                if (pageIndex == nPageIndex)
                    btn->setChecked(true);
            }
        }
    }

    pushButtonPrePage->setEnabled(nPageIndex != 1);
    pushButtonNextPage->setEnabled(nPageIndex != nTotalPage);
}

void QhPagingPrivate::onPageIndexMoreClicked()
{
    if (sender() == buttonMoreBegin) {
        int pageIndex = nPageIndex - (nMaxPageChooseSize - 2);
        if (pageIndex < 1)
            pageIndex = 1;
        toPageIndex(pageIndex);
    } else {
        int pageIndex = nPageIndex + (nMaxPageChooseSize - 2);
        if (pageIndex > nTotalPage)
            pageIndex = nTotalPage;
        toPageIndex(pageIndex);
    }
}

void QhPagingPrivate::toPageIndex(int index)
{
    if (index < 1 || index > nTotalPage)
        return;

    // 选中第一页，上一页按钮禁用
    // 选中最后一页，下一页按钮禁用
    pushButtonPrePage->setEnabled(index > 1);
    pushButtonNextPage->setEnabled(index < nTotalPage);

    if (nPageIndex != index) {
        nPageIndex = index;
        emit p->pageIndexChanged(index);
    }
    resetPage();
}

QhPagingSizeProxy::~QhPagingSizeProxy()
{
}

QString QhPagingSizeProxy::appName() const
{
    return _appName;
}

void QhPagingSizeProxy::setAppName(const QString &name)
{
    _appName = name;
}

void QhPagingSizeProxy::set(const QString &pageCode, int pageSize)
{
    _sizes[pageCode] = pageSize;
    save(QString());
}

void QhPagingSizeProxy::remove(const QString &pageCode)
{
    _sizes.remove(pageCode);
    save(pageCode);
}

int QhPagingSizeProxy::get(const QString &pageCode)
{
    if (_sizes.contains(pageCode))
        return _sizes.value(pageCode);

    QString fileName = getFilePath();
    QFile file(fileName);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        return 0;
    }

    auto obj = QJsonDocument::fromJson(file.readAll()).object();
    if (obj.contains(pageCode)) {
        int size = obj.value(pageCode).toInt();
        _sizes[pageCode] = size;
        return size;
    }

    return 0;
}

QString QhPagingSizeProxy::getFilePath() const
{
    QString appName = _appName.isEmpty() ? QApplication::applicationName() : _appName;
    QString newDir = QString("%1/%2").arg(QStandardPaths::writableLocation(QStandardPaths::TempLocation), appName);
    QDir dir(newDir);
    if (!dir.exists()) {
        dir.mkpath(newDir);
    }
    return newDir + "/paging_size_record.json";
}

void QhPagingSizeProxy::save(const QString &removeCode)
{
    QString fileName = getFilePath();
    QFile file(fileName);

    QByteArray data;
    if (file.open(QFile::ReadOnly | QFile::Text)) {
        data = file.readAll();
        file.close();
    }

    auto obj = QJsonDocument::fromJson(data).object();
    if (!removeCode.isEmpty() && obj.contains(removeCode)) {
        obj.remove(removeCode);
    }
    for (auto it = _sizes.begin(); it != _sizes.end(); ++it) {
        obj[it.key()] = it.value();
    }

    if (file.open(QFile::WriteOnly | QFile::Truncate | QFile::Text)) {
        auto out = QJsonDocument(obj).toJson(QJsonDocument::Indented);
        file.write(out);
        file.close();
    }
}

QhPagingSizeManage *QhPagingSizeManage::instance()
{
    static QhPagingSizeManage s_instance;
    return &s_instance;
}

QhPagingSizeManage::QhPagingSizeManage() : _bRecord(true), _proxy(new QhPagingSizeProxy)
{
}

QhPagingSizeManage::~QhPagingSizeManage()
{
    if (_proxy)
        delete _proxy;
    _proxy = nullptr;
}

bool QhPagingSizeManage::isRecord() const
{
    return _bRecord;
}

void QhPagingSizeManage::setRecord(bool b)
{
    _bRecord = b;
}

QhPagingSizeProxy *QhPagingSizeManage::proxy() const
{
    return _proxy;
}

void QhPagingSizeManage::setProxy(QhPagingSizeProxy *proxy)
{
    if (_proxy)
        delete _proxy;
    _proxy = proxy;
}

int QhPagingSizeManage::get(const QString &pageCode)
{
    if (_bRecord && _proxy && !pageCode.isEmpty())
        return _proxy->get(pageCode);
    return 0;
}

void QhPagingSizeManage::set(const QString &pageCode, int pageSize)
{
    if (_bRecord && _proxy && !pageCode.isEmpty())
        _proxy->set(pageCode, pageSize);
}

void QhPagingSizeManage::remove(const QString &pageCode)
{
    if (_bRecord && _proxy && !pageCode.isEmpty())
        _proxy->remove(pageCode);
}
