#include "qhimageutil.h"
#include <QPainter>
#include <QSvgRenderer>
#include <QScreen>
#include <QGuiApplication>
#include <QDomDocument>
#include <QFile>
#include <QRegularExpression>
#include <QDebug>
#ifdef WIN32
#include <Windows.h>

#pragma comment(lib, "gdi32.lib")
#endif

QPixmap QhImageUtil::pixmap(
    const QString &path, const QSize &size, Qt::AspectRatioMode aspectMode, Qt::TransformationMode mode)
{
    QPixmap pixmap(path);
    if (size.isValid()) {
        pixmap = pixmap.scaled(size, aspectMode, mode);
    }
    return pixmap;
}

QPixmap QhImageUtil::svgToPixmap(const QString &svgPath, const QColor &color, const QSize &size)
{
    QImage image(size.isValid() ? size : QSize(20, 20), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);

    QPainter painter(&image);

    QSvgRenderer svg(svgPath);
    painter.setBrush(color);
    painter.setPen(color);
    svg.render(&painter);

    auto img = QPixmap::fromImage(image);

    QPainter qp(&img);
    qp.setCompositionMode(QPainter::CompositionMode_SourceIn);
    qp.fillRect(img.rect(), QColor(color));
    qp.end();

    return img;
}

QIcon QhImageUtil::svgToIcon(const QString &svgPath, const QColor &color, const QSize &size)
{
    QPixmap img = svgToPixmap(svgPath, color, size);

    QIcon icon;
    icon.addPixmap(img, QIcon::Normal, QIcon::On);
    return icon;
}

void QhImageUtil::processSvgNode(QDomNode *node, const QString &oldColor, const QString &newColor)
{
    if (node->isElement()) {
        QDomElement element = node->toElement();

        // 修改 fill
        if (element.hasAttribute("fill")) {
            QString value = element.attribute("fill");
            if (value.compare("none", Qt::CaseInsensitive) != 0 && (oldColor.isEmpty() || oldColor == value)) {
                element.setAttribute("fill", newColor);
            }
        }

        // 修改 stroke
        if (element.hasAttribute("stroke")) {
            QString value = element.attribute("stroke");
            if (value.compare("none", Qt::CaseInsensitive) != 0 && (oldColor.isEmpty() || oldColor == value)) {
                element.setAttribute("stroke", newColor);
            }
        }

        // 修改 style
        // style="fill: #FF0000; stroke: #00FF00; stroke-width: 2; fill-opacity: 0.5;"
        if (element.hasAttribute("style")) {
            QString style = element.attribute("style");

            QString result;
            int lastPos = 0;

            // QRegularExpression reg("((fill|stroke)\\s*:\\s*([^;]+))", QRegularExpression::CaseInsensitiveOption);
            QRegularExpression reg("(fill|stroke)\\s*:\\s*([^;]+)");
            QRegularExpressionMatchIterator it = reg.globalMatch(style);
            while (it.hasNext()) {
                QRegularExpressionMatch match = it.next();
                result += style.mid(lastPos, match.capturedStart() - lastPos);

                QString oldValue = match.captured(2).trimmed();
                if (oldValue.compare("none", Qt::CaseInsensitive) == 0 ||
                    (!oldColor.isEmpty() && oldColor != oldValue)) {
                    result += match.captured(0);
                } else {
                    result += match.captured(1) + ":" + newColor;
                }
                lastPos = match.capturedEnd();
            }

            result += style.mid(lastPos);
            element.setAttribute("style", result);
        }

        // 递归处理子节点
        QDomNode child = node->firstChild();
        while (!child.isNull()) {
            processSvgNode(&child, oldColor, newColor);
            child = child.nextSibling();
        }
    }
}

bool QhImageUtil::svgReplaceColor(const QString &svgPath, const QString &newPath, const QColor &newColor)
{
    return svgReplaceColor(svgPath, newPath, QColor(), newColor);
}

bool QhImageUtil::svgReplaceColor(
    const QString &svgPath, const QString &newPath, const QColor &replaceColor, const QColor &newColor)
{
    QFile file(svgPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "file " << svgPath << " open error: " << file.errorString();
        return false;
    }

    QDomDocument doc;
    if (!doc.setContent(&file)) {
        file.close();
        return false;
    }
    file.close();

    // 从根节点开始递归遍历
    QDomElement root = doc.documentElement();
    if (root.isNull()) {
        qWarning() << "SVG root is empty!";
        return false;
    }
    processSvgNode(
        &root, replaceColor.isValid() ? replaceColor.name(QColor::HexRgb) : QString(), newColor.name(QColor::HexRgb));

    QFile outFile(newPath);
    if (!outFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qWarning() << "file " << newPath << " write error: " << file.errorString();
        return false;
    }

    outFile.write(doc.toByteArray(4));
    outFile.close();
    return true;
}

QColor QhImageUtil::getScreenColorAt(const QPoint &pos)
{
#ifdef WIN32
#if 0
    HDC hdc = GetDC(nullptr);
    COLORREF cr = GetPixel(hdc, pos.x(), pos.y());
    ReleaseDC(nullptr, hdc);
    if (cr == CLR_INVALID)
        return QColor();
    return QColor(GetRValue(cr), GetGValue(cr), GetBValue(cr));
#else
    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hbm = CreateCompatibleBitmap(hdcScreen, 1, 1);
    HGDIOBJ old = SelectObject(hdcMem, hbm);

    // 把屏幕 (x, y) 处的 1x1 像素拷贝到内存 DC
    BitBlt(hdcMem, 0, 0, 1, 1, hdcScreen, pos.x(), pos.y(), SRCCOPY);

    // 从内存位图取像素
    COLORREF cr = GetPixel(hdcMem, 0, 0);

    SelectObject(hdcMem, old);
    DeleteObject(hbm);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);

    if (cr == CLR_INVALID)
        return QColor();
    return QColor(GetRValue(cr), GetGValue(cr), GetBValue(cr));
#endif
#else
    QScreen *screen = QGuiApplication::screenAt(pos);
    if (!screen) {
        screen = QGuiApplication::primaryScreen();
    }

    // 将全局坐标转换为该屏幕的本地坐标
    QPoint localPos = screen->geometry().topLeft();
    int localX = pos.x() - localPos.x();
    int localY = pos.y() - localPos.y();

    // 截取 1x1 像素
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QPixmap pixmap = screen->grab(QRect(localX, localY, 1, 1));
#else
    QPixmap pixmap = screen->grabWindow(0, localX, localY, 1, 1);
#endif

    // 转换为 QImage 并读取颜色
    QImage image = pixmap.toImage();
    if (image.isNull() || image.width() < 1 || image.height() < 1)
        return QColor();

    int cx = image.width() / 2;
    int cy = image.height() / 2;
    return QColor(image.pixel(cx, cy));
#endif
}
