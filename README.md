# QtHandy
QtHandy封装了QT Widgets开发过程中常用的UI组件以及其他非UI功能。<br>
**[QT界面组件]** 通过qss调整样式<br>
**[QhLogger]** 日志库，异步日志入队吞吐量百万级别，支持自定日志输出等，便于记录界面日志<br>
**[QhWidgetZoom]** 支持界面缩放，可以自定义界面缩放倍数<br>
**[QSS]** qss的svg图片支持颜色设置，在.svg后面添加[#FF0000]，示例：url(:/resources/imgs/close.svg[#FF0000])<br>
**[其他]** 托盘功能（支持图标闪烁等）、单例程序、数据包装器等；<br>

- 目前测试的QT版本：5.12(Windows 10)、5.15(Windows 10)、6.6(Windows 10)
- 如果编译不通过，请根据QT版本自行调整

## 目录

- [功能](#功能)
- [使用](#使用)
- [贡献](#贡献)
- [常见问题](#常见问题)
- [许可证](#许可证)
- [联系](#联系)

## 功能

| 类型   | 名称                                                              | 描述                                                                                                       | 状态               |
| ---- | --------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------- | ---------------- |
| 窗口组件 | QhFramelessMainWindow<br>QhFramelessWidget<br>QhFramelessDialog | **无边框窗口**<br>1.拖动拉伸都是系统级别的；<br>2.目前存在部分瑕疵：<br> 1）windows可拉伸时底部会有一个像素的丢失;<br> 2）由于linux版本太多，可能需要更具实际情况调整； | 完成               |
| 窗口组件 | QhPushButton [示例图](#UI_BUTTON)                                | **按钮**                                                                               | 完成               |
| 窗口组件 | QhCheckBox                                                      | **复选框**（可以锁住状态，界面点击时不切换状态）                                                                               | 完成               |
| 窗口组件 | QhComboBox                                                      | **下拉框**（可以限制鼠标滚轮切换值）                                                                                     | 完成               |
| 窗口组件 | QhLabel [示例图](#UI_LABEL)                                        | **文本标签**（支持换行、省略号显示、必填项符号“*”）                                                                            | 完成               |
| 窗口组件 | QhLineEdit [示例图](#UI_LINEEDIT)                                  | **行编辑器**（支持图标、输入校验、输入长度限制等）                                                                              | 完成               |
| 窗口组件 | QhLineEditDateTime [示例图](#UI_DATETIME)                          | **日期时间行编辑器**                                                                                             | 完成               |
| 窗口组件 | QhProgressBar [示例图](#UI_PROGRESSBAR)                            | **进度条**（支持水平线性、圆形、仪表盘进度条）                                                                                | 完成               |
| 窗口组件 | QhTableWidget  [示例图](#UI_TABLE)                                | **表格**（支持复选框、固定表头和表尾、表头筛选定制等）                                                                                | 完成               |
| 窗口组件 | QhDateTimePicker [示例图](#UI_DATETIME)                            | **日志时间选择器控件**                                                                                            | 完成               |
| 窗口组件 | QhTimePicker [示例图](#UI_PAGING)                                  | **时间选择器控件**                                                                                              | 完成               |
| 窗口组件 | QhRadarChart [示例图](#UI_RADARCHART)                              | **雷达图**（目前主要支持数据分布样式）                                                                                    | 完成               |
| 窗口组件 | QhFloating                                                      | **悬浮窗口**                                                                                                 | 完成               |
| 窗口组件 | QhNavbar                                                        | **导航栏**                                                                                                  | <mark>进行中</mark> |
| 窗口组件 | QhBasePopup                                                     | **弹窗基类**（统一弹窗样式）                                                                                         | 完成               |
| 窗口组件 | QhMessageBox                                                    | **消息弹窗**（类似QMessageBox，只是自定义了样式）                                                                         | 完成               |
| 窗口组件 | QhLoading                                                       | **加载框**（在执行耗时操作时，可以显示价值框）                                                                                | 完成               |
| 单利进程 | QhSingletonProcess                                              | **单利进程**（保证同时只能启动一个界面程序）                                                                                 | 完成               |
| 日志   | QhLogger                                                        | **日志记录工具**（支持同步、异步写日志）                                                                                   | 完成               |
| 数据   | QhDTWrapper                                                     | **数据类型包装器**                                                                                              | 完成               |
| 数据库  | QhDataBase                                                      | **数据库类相关**                                                                                               | <mark>进行中</mark> |
| 工具类  | semvertool                                                      | **版本号工具类**（主要用于判断版本号的大小）                                                                                 | 完成               |
| 工具类  | QhWidgetUtil                                                    | **窗口工具类**                                                                                                | 完成               |
| 工具类  | QhMathUtil                                                      | **数学相关工具类**                                                                                              | <mark>进行中</mark> |
| 工具类  | QhImageUtil                                                     | **图片相关工具类**                                                                                              | <mark>进行中</mark> |
| 工具类  | QhFileUtil                                                      | **文件相关工具类**                                                                                              | <mark>进行中</mark> |

### 界面组件参考图

<span id="UI_DATETIME"></span>

<span id="UI_BUTTON"></span>
#### 按钮
示例图 <br>
<img src="docs/Images/buttons.png" title="" alt="logo" width="800">

#### 日期时间

示例图(样式可以通过qss修改) <br>
<img src="docs/Images/datetimepicker.png" title="" alt="logo" width="800">

<span id="UI_PAGING"></span>

#### 分页控件

示例图(样式可以通过qss修改) <br>
<img src="docs/Images/paging.png" title="" alt="logo" width="827">

<span id="UI_BASEPOPUP"></span>

#### 弹窗基类

使用场景：在项目中，弹窗的基本样式都是一样的，只是内容不一样，使用弹窗基类就可以保证弹窗样式保持一致。<br>
使用弹窗的几种方式，在Windows、Mac下支持圆角，示例图 <br>
<img src="docs/Images/basepopup1.png" title="" alt="logo" width="277">
<img src="docs/Images/basepopup2.png" title="" alt="logo" width="308">
<img src="docs/Images/basepopup3.png" title="" alt="logo" width="421">

<span id="UI_LABEL"></span>

#### 标签

<img src="docs/Images/label.png" title="" alt="logo" width="447">

<span id="UI_LINEEDIT"></span>

#### 行编辑器

<img title="" src="docs/Images/lineedit.png" alt="logo" width="800">

<span id="UI_PROGRESSBAR"></span>
#### 进度条
<img src="docs/Images/progressbar.png" title="" alt="logo" width="677">

<span id="UI_RADARCHART"></span>
#### 雷达图
<img src="docs/Images/radarchart.png" title="" alt="logo" width="447">

<span id="UI_TABLE"></span>
#### 表格
<img src="docs/Images/table.png" title="" alt="logo" width="800">
<img src="docs/Images/table2.png" title="" alt="logo" width="800">

## 使用

1. QT编译成动态库的方式调用
2. 用法可以参考Example或Test中的示例
3. 示例代码：
```
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // 保证只能启动一个进程界面
    if (!QhSingletonProcess::instance().bind("proccess_unique_code")) {
        qInfo() << "Process is already running.";
        QhSingletonProcess::instance().sendMessage(QhSingletonProcess::MT_Activated);
        QhSingletonProcess::instance().unbind();
        return 0;
    }
    
    // 1）开启日志记录
    QhLoggerConfig logConfig;
    logConfig.bStart = true;
    logConfig.storageDirectory = "/temp";
    gHLOGgers->addModule()->start(logConfig, true);
    // 2）使用宏定义写日志
    HLOG_DEBUG("app start...");
    // 3）记录QtDebug相关日志
    qDebug() << "app start";
    
    // 启用界面缩放功能（高分辨率下，控制显示缩放大小）
    QhWidgetZoom::instance().setEnableZoom(true);
    QhWidgetZoom::instance().setZoom(1.25);
    
    // 设置样式
    QString qss = readQss();
    // 根据界面缩放，放大qss中对应的大小，保证缩放一致
    qss = QhWidgetZoom::instance().zoomQssPx(qss);
    // svg颜色替换，可以通过[#FF0000]控制svg颜色，示例：url(:/resources/imgs/close.svg[#FF0000]);
    qss = QhStyle::qssReplaceSvgColor(qss);
    qApp->setStyleSheet(qss);
    
    Widget w;
    
    // 当前界面启动后，再点击启动该界面时，不会创建新的的界面进程，而是激活当前界面进程
    QObject::connect(&QhSingletonProcess::instance(), 
        &QhSingletonProcess::receivedMessage, [&w](int type, const QString &data) {
            if (type == QhSingletonProcess::MT_Activated) {
                QhWidgetUtil::activateWindow(&w, w->oldWindowState());
            }
        });

    w.show();
    
    auto ret = a.exec();
    
    // 退出程序时，清理资源
    // 1）释放单利进程
    QhSingletonProcess::instance().unbind();
    // 2）清理临时生成qss的.svg图片
    QhStyle::clearQssReplaceSvgFile();
    // 3）释放日志资源    
    gHLOGgers->deleteAllModules(true);
    
    return ret;
}
```

## 贡献

欢迎贡献！如果你想贡献代码，通常需要进行以下步骤：<br>

1. Fork 该仓库。
2. 创建一个新的分支 (git checkout -b feature-branch)。
3. 提交你的修改 (git commit -am 'Add new feature')。
4. 推送到分支 (git push origin feature-branch)。
5. 创建一个 Pull Request。

## 常见问题

## 许可证

该项目遵循 MIT 许可证，详情请查看 LICENSE 文件。

## 联系

如果你有任何问题或建议，可以通过以下方式联系我们：

- Email: 1984989012@qq.com
