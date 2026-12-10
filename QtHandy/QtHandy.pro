QT += gui widgets network svg xml sql

TEMPLATE = lib
DEFINES += QTHANDY_LIBRARY

CONFIG += c++11

msvc {
    QMAKE_CFLAGS += /utf-8
    QMAKE_CXXFLAGS += /utf-8
}

# 无边框依赖
unix: !macx {
    QT += x11extras
    LIBS += -lX11 -lXext
    # -lXi
    #-lxcb-xinput (只需要头文件的结构体)
}
macx {
    LIBS += -framework AppKit
}

include($$PWD/../Global.pri)

# mode QCustomplot
#DEFINES += USE_MODULE_QCUSTOMPLOT
contains(DEFINES, USE_MODULE_QCUSTOMPLOT) {
    message('module: USE_MODULE_QCUSTOMPLOT')
    include($$PWD/3rdparty/qcustomplot/qcustomplot.pri)

    SOURCES += \
    components/chart/qhcustomplotex.cpp

    HEADERS += \
    components/chart/qhcustomplotex.h \
    components/chart/qhcustomplotex_p.h
}

INCLUDEPATH += $$PWD/core
INCLUDEPATH += $$PWD/core/logger
INCLUDEPATH += $$PWD/components
INCLUDEPATH += $$PWD/components/style
INCLUDEPATH += $$PWD/components/framelesswindow
INCLUDEPATH += $$PWD/components/basic
INCLUDEPATH += $$PWD/components/complex
INCLUDEPATH += $$PWD/components/customized
INCLUDEPATH += $$PWD/components/framework
INCLUDEPATH += $$PWD/util

SOURCES += \
    components/basic/qhcheckbox.cpp \
    components/basic/qhcombobox.cpp \
    components/basic/qhlabel.cpp \
    components/basic/qhlineedit.cpp \
    components/basic/qhlineeditdatetime.cpp \
    components/basic/qhlineeditsearch.cpp \
    components/basic/qhloadingbutton.cpp \
    components/basic/qhprogressbar.cpp \
    components/basic/qhpushbutton.cpp \
    components/basic/qhradiobutton.cpp \
    components/basic/qhscrollbar.cpp \
    components/basic/qhslider.cpp \
    components/basic/qhtextbrowser.cpp \
    components/basic/qhtextedit.cpp \
    components/basic/qhtooltip.cpp \
    components/chart/qhradarchart.cpp \
    components/complex/qhdatepicker.cpp \
    components/complex/qhdatetimepicker.cpp \
    components/complex/qhfloating.cpp \
    components/complex/qhheaderview.cpp \
    components/complex/qhheaderviewfilter.cpp \
    components/complex/qhheaderviewitem.cpp \
    components/complex/qhmcombobox.cpp \
    components/complex/qhnavbar.cpp \
    components/complex/qhnavbaritem.cpp \
    components/complex/qhnavbarproxy.cpp \
    components/complex/qhpaging.cpp \
    components/complex/qhstyleditemdelegate.cpp \
    components/complex/qhtablewidget.cpp \
    components/complex/qhtablewidgetitem.cpp \
    components/complex/qhtimepicker.cpp \
    components/customized/qhalphaslider.cpp \
    components/customized/qhbasepopup.cpp \
    components/customized/qhbasepopupcontent.cpp \
    components/customized/qhcolorpicker.cpp \
    components/customized/qhcustommenu.cpp \
    components/customized/qhgradientslider.cpp \
    components/customized/qhhueslider.cpp \
    components/customized/qhloading.cpp \
    components/customized/qhmessagebox.cpp \
    components/customized/qhmwclosechoose.cpp \
    components/customized/qhscreencolorpicker.cpp \
    components/customized/qhspin.cpp \
    components/customized/qhsvpanel.cpp \
    components/framelesswindow/qhframelesswindow.cpp \
    components/framelesswindow/qhframelesswindow_unix.cpp \
    components/framelesswindow/qhframelesswindow_windows.cpp \
    components/framelesswindow/qhwidgetmoveresize.cpp \
    components/framework/qhflowlayout.cpp \
    components/framework/qhpage.cpp \
    components/framework/qhpagemanager.cpp \
    components/framework/qhwidgetzoom.cpp \
    components/style/qhqss.cpp \
    components/style/qhqssmanager.cpp \
    components/style/qhqssparser.cpp \
    components/style/qhstyle.cpp \
    core/database/qhdatabase.cpp \
    core/database/qhsqltemplate.cpp \
    core/logger/qhlogger.cpp \
    core/logger/qhloggerappender.cpp \
    core/logger/qhloggerconfig.cpp \
    core/logger/qhloggerfileappender.cpp \
    core/logger/qhloggermessage.cpp \
    core/qhbaseuiconfig.cpp \
    core/qhsingletonprocess.cpp \
    core/qhsystemtrayicon.cpp \
    util/qhfileutil.cpp \
    util/qhimageutil.cpp \
    util/qhmathutil.cpp \
    util/qhutil.cpp \
    util/qhwidgetutil.cpp \
    util/semvertool.cpp

HEADERS += \
    QH_global.h \
    components/basic/qhcheckbox.h \
    components/basic/qhcheckbox_p.h \
    components/basic/qhcombobox.h \
    components/basic/qhcombobox_p.h \
    components/basic/qhlabel.h \
    components/basic/qhlabel_p.h \
    components/basic/qhlineedit.h \
    components/basic/qhlineedit_p.h \
    components/basic/qhlineeditdatetime.h \
    components/basic/qhlineeditdatetime_p.h \
    components/basic/qhlineeditsearch.h \
    components/basic/qhlineeditsearch_p.h \
    components/basic/qhloadingbutton.h \
    components/basic/qhloadingbutton_p.h \
    components/basic/qhprogressbar.h \
    components/basic/qhprogressbar_p.h \
    components/basic/qhpushbutton.h \
    components/basic/qhpushbutton_p.h \
    components/basic/qhradiobutton.h \
    components/basic/qhscrollbar.h \
    components/basic/qhslider.h \
    components/basic/qhtextbrowser.h \
    components/basic/qhtextbrowser_p.h \
    components/basic/qhtextedit.h \
    components/basic/qhtextedit_p.h \
    components/basic/qhtooltip.h \
    components/basic/qhtooltip_p.h \
    components/chart/qhradarchart.h \
    components/chart/qhradarchart_p.h \
    components/complex/qhdatepicker.h \
    components/complex/qhdatepicker_p.h \
    components/complex/qhdatetimepicker.h \
    components/complex/qhdatetimepicker_p.h \
    components/complex/qhfloating.h \
    components/complex/qhfloating_p.h \
    components/complex/qhheaderview.h \
    components/complex/qhheaderview_p.h \
    components/complex/qhheaderviewfilter.h \
    components/complex/qhheaderviewitem.h \
    components/complex/qhmcombobox.h \
    components/complex/qhmcombobox_p.h \
    components/complex/qhnavbar.h \
    components/complex/qhnavbar_p.h \
    components/complex/qhnavbaritem.h \
    components/complex/qhnavbarproxy.h \
    components/complex/qhpaging.h \
    components/complex/qhpaging_p.h \
    components/complex/qhstyleditemdelegate.h \
    components/complex/qhstyleditemdelegate_p.h \
    components/complex/qhtablewidget.h \
    components/complex/qhtablewidget_p.h \
    components/complex/qhtablewidgetitem.h \
    components/complex/qhtimepicker.h \
    components/complex/qhtimepicker_p.h \
    components/customized/qhalphaslider.h \
    components/customized/qhalphaslider_p.h \
    components/customized/qhbasepopup.h \
    components/customized/qhbasepopup_p.h \
    components/customized/qhbasepopupcontent.h \
    components/customized/qhcolorpicker.h \
    components/customized/qhcolorpicker_p.h \
    components/customized/qhcustommenu.h \
    components/customized/qhcustommenu_p.h \
    components/customized/qhgradientslider.h \
    components/customized/qhgradientslider_p.h \
    components/customized/qhhueslider.h \
    components/customized/qhhueslider_p.h \
    components/customized/qhloading.h \
    components/customized/qhloading_p.h \
    components/customized/qhmessagebox.h \
    components/customized/qhmessagebox_p.h \
    components/customized/qhmwclosechoose.h \
    components/customized/qhmwclosechoose_p.h \
    components/customized/qhscreencolorpicker.h \
    components/customized/qhscreencolorpicker_p.h \
    components/customized/qhspin.h \
    components/customized/qhspin_p.h \
    components/customized/qhsvpanel.h \
    components/customized/qhsvpanel_p.h \
    components/framelesswindow/qhframelesswindow.h \
    components/framelesswindow/qhframelesswindow_p.h \
    components/framelesswindow/qhwidgetmoveresize.h \
    components/framelesswindow/qhwidgetmoveresize_p.h \
    components/framework/qhflowlayout.h \
    components/framework/qhflowlayout_p.h \
    components/framework/qhpage.h \
    components/framework/qhpage_p.h \
    components/framework/qhpagemanager.h \
    components/framework/qhpagemanager_p.h \
    components/framework/qhwidgetzoom.h \
    components/framework/qhwidgetzoom_p.h \
    components/style/qhqss.h \
    components/style/qhqss_p.h \
    components/style/qhqssmanager.h \
    components/style/qhqssparser.h \
    components/style/qhstyle.h \
    core/database/qhdatabase.h \
    core/database/qhdatabase_p.h \
    core/database/qhsqltemplate.h \
    core/database/qhsqltemplate_p.h \
    core/logger/qhlogger.h \
    core/logger/qhlogger_p.h \
    core/logger/qhloggerappender.h \
    core/logger/qhloggerconfig.h \
    core/logger/qhloggerdefine.h \
    core/logger/qhloggerfileappender.h \
    core/logger/qhloggerfileappender_p.h \
    core/logger/qhloggermessage.h \
    core/qhbaseuiconfig.h \
    core/qhbaseuiconfig_p.h \
    core/qhdtidrecord.h \
    core/qhdtwrapper.h \
    core/qhsingletonprocess.h \
    core/qhsingletonprocess_p.h \
    core/qhsystemtrayicon.h \
    core/qhsystemtrayicon_p.h \
    qhdefine.h \
    qhmacro.h \
    util/qhfileutil.h \
    util/qhimageutil.h \
    util/qhmathutil.h \
    util/qhutil.h \
    util/qhwidgetutil.h \
    util/semvertool.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    ../README.md

RESOURCES += \
    qthandy_style_res.qrc
