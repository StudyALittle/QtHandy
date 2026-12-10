#ifndef QHTEXTBROWSER_H
#define QHTEXTBROWSER_H

#include <QTextBrowser>
#include "QH_global.h"

class QhTextBrowserPrivate;

class QTHANDY_EXPORT QhTextBrowser : public QTextBrowser
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhTextBrowser)

public:
    QhTextBrowser(QWidget *parent = nullptr);
    ~QhTextBrowser();

    Qt::Alignment textAlignment() const;

    qreal lineHeight(int blockNumber = 0) const;
    static qreal lineHeight(int blockNumber, QTextDocument *document);

    /// @brief 设置文本 aligent, 目前只支持 Qt::AlignVCenter
    void setTextAlignment(Qt::Alignment align = Qt::AlignVCenter);

    /// @brief 设置文本行高，示例：setLineHeight(150)，150%（即 1.5 倍行距）
    void setLineHeight(qreal height);
    static void setLineHeight(qreal height, QTextDocument *document);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updateVerticalAlignment();
};

#endif // QHTEXTBROWSER_H
