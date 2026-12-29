#ifndef QHLOADINGBUTTON_H
#define QHLOADINGBUTTON_H

#include "customized/qhspin.h"
#include "qhpushbutton.h"
#include "QH_global.h"

class QhLoadingButtonPrivate;

class QTHANDY_EXPORT QhLoadingButton : public QhPushButton
{
    Q_OBJECT
    Q_PRIVATE_VARIABLE(QhLoadingButton)

public:
    enum SpinState {
        SpinClosed, // 加载状态已经关闭
        WaitSpin,   // 等待加载
        Spinning    // 加载状态
    };

    QhLoadingButton(QWidget *parent = nullptr);
    QhLoadingButton(const QString &text, QWidget *parent = nullptr);
    ~QhLoadingButton();

    QhSpin *spinLeft();

    /// @brief 开启加载状态
    /// @param ms: 加载控件旋转速度
    void start(int ms = 200);

    /// @brief 延迟开启加载状态
    /// @param delayTime: 延迟时间（毫秒）
    ///     -- 延迟delayTime毫秒显示加载状态，
    ///     -- 延迟时间内调用stop，不会开启加载状态
    /// @param minDisplayTime: 最小显示时间（毫秒）
    ///     -- 大于0时，显示加载状态后，在调用stop()停止时，
    ///     -- 可能不会立即停止，该状态至少存在minDisplayTime毫秒
    void startDelay(int delayTime = 200, int minDisplayTime = 2000, int ms = 200);

    /// @brief 停止加载状态
    void stop(bool bImageMode = false);

    /// @brief 是否正在加载状态
    SpinState spinState() const;

    void addMinWidth(int addWidth = 0);
    void restoreWidth();

protected:
    void setSpinState(SpinState state);
    void startSpin(int ms);
    void stopSpin(bool bImageMode);

signals:
    /// @brief 旋转（加载）状态变化
    void spinStateChanged(int newState, int oldState);
};

#endif // QHLOADINGBUTTON_H
