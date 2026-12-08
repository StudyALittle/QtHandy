#ifndef QHIMAGEUTIL_H
#define QHIMAGEUTIL_H

#include <QIcon>
#include <QImage>
#include <QPixmap>
#include "QH_global.h"

class QDomNode;

class QTHANDY_EXPORT QhImageUtil
{
public:
    static QPixmap pixmap(const QString &path, const QSize &size = QSize(),
        Qt::AspectRatioMode aspectMode = Qt::KeepAspectRatio, Qt::TransformationMode mode = Qt::SmoothTransformation);

    static QPixmap svgToPixmap(const QString &svgPath, const QColor &color, const QSize &size = QSize());

    /// @brief svg转icon
    static QIcon svgToIcon(const QString &svgPath, const QColor &color = QColor(), const QSize &size = QSize());

    /// @brief 替换svg文件颜色
    /// @param svgPath: svg路径
    /// @param newPath: 替换后存储svg的路径
    /// @param replaceColor: 要替换的颜色（无效时替换所有颜色）
    /// @param newColor: 替换后的新颜色
    /// @return
    static bool svgReplaceColor(const QString &svgPath, const QString &newPath, const QColor &newColor);
    static bool svgReplaceColor(
        const QString &svgPath, const QString &newPath, const QColor &replaceColor, const QColor &newColor);

    static QColor getScreenColorAt(const QPoint &pos);

protected:
    static void processSvgNode(QDomNode *node, const QString &oldColor, const QString &newColor);
};

#endif // QHIMAGEUTIL_H
