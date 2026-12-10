#include "qhtextbrowser.h"
#include "qhtextbrowser_p.h"
#include <QTextFrame>
#include <QTextFrameFormat>
#include <qhdtwrapper.h>

QhTextBrowser::QhTextBrowser(QWidget *parent) : QTextBrowser(parent), d(new QhTextBrowserPrivate)
{
    // setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // setFrameShape(QFrame::NoFrame);
}

QhTextBrowser::~QhTextBrowser()
{
}

Qt::Alignment QhTextBrowser::textAlignment() const
{
    return d->textAlignment;
}

qreal QhTextBrowser::lineHeight(int blockNumber) const
{
    return lineHeight(blockNumber, this->document());
}

qreal QhTextBrowser::lineHeight(int blockNumber, QTextDocument *document)
{
    int cnt = document->blockCount();
    if (blockNumber < 0 || blockNumber >= cnt)
        return 0.0f;

    auto block = document->findBlockByNumber(blockNumber);
    return block.blockFormat().lineHeight();
}

void QhTextBrowser::setTextAlignment(Qt::Alignment align)
{
    d->textAlignment = align;
}

void QhTextBrowser::setLineHeight(qreal height)
{
    setLineHeight(height, this->document());
}

void QhTextBrowser::setLineHeight(qreal height, QTextDocument *document)
{
    for (QTextBlock block = document->begin(); block.isValid(); block = block.next()) {
        QTextBlockFormat fmt = block.blockFormat();
        fmt.setLineHeight(height, QTextBlockFormat::ProportionalHeight);
        QTextCursor blockCursor(block);
        blockCursor.setBlockFormat(fmt);
    }
}

void QhTextBrowser::resizeEvent(QResizeEvent *event)
{
    QTextBrowser::resizeEvent(event);
    updateVerticalAlignment();
}

void QhTextBrowser::updateVerticalAlignment()
{
    QTextDocument *doc = document();
    QTextFrame *rootFrame = doc->rootFrame();
    QTextFrameFormat format = rootFrame->frameFormat();

    if (!d->topMargin.isValid())
        d->topMargin = format.topMargin();

    // doc->setDocumentMargin(topMargin);
    qreal textHeight = doc->size().height();
    qreal viewHeight = viewport()->height();

    qreal topMargin = 0.0f;
    if (d->textAlignment & Qt::AlignVCenter) {
        topMargin = qMax(0.0, (viewHeight - textHeight) / 2.0);
    } else {
        topMargin = d->topMargin.value();
    }

    if (!qFuzzyCompare(topMargin, format.topMargin())) {
        format.setTopMargin(topMargin);
        rootFrame->setFrameFormat(format);
    }
}

QhTextBrowserPrivate::QhTextBrowserPrivate()
{
}

QhTextBrowserPrivate::~QhTextBrowserPrivate()
{
}
