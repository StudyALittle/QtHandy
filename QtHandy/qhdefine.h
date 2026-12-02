#ifndef QHDEFINE_H
#define QHDEFINE_H

#include <QColor>
#include <QImage>
#include <QSize>
#include <QMargins>

namespace Qh
{
/// @brief  界面缩放方式
enum ZoomWay {
    Zoom_Off,    // 不缩放
    Zoom_On,     // 启用缩放（跟随系统）
    Zoom_Custom, // 自定义缩放
};

/// @brief 界面程序退出方式
enum ExitWay {
    Exit_ToTray,  // 最小化到托盘
    Exit_Program, // 退出程序
};
} // namespace Qh

#endif // QHDEFINE_H
