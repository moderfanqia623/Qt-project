QT = core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TEMPLATE = lib
CONFIG += staticlib
CONFIG += c++17
DEFINES += UNICODE

win32-msvc {
    QMAKE_CXXFLAGS += -wd4819   # disable msvc 4819 warning
}

unix:CONFIG(release, debug|release) {
    # C++ 编译选项
    QMAKE_CXXFLAGS += -fPIE \
                      -pie \
                      -fstack-protector-strong \
                      -D_FORTIFY_SOURCE=2 \
                      -Wformat \
                      -Wformat-security

    # 链接器选项
    QMAKE_LFLAGS += -Wl,-z,relro,-z,now \
                    -Wl,-z,noexecstack \
                    -pie \
                    -Wl,--strip-all \
                    -Wl,-rpath,'\$$ORIGIN' -Wl,-rpath,'\$$ORIGIN/lib'
}

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

unix {
    CONFIG(release, debug|release): {
        TARGET = ConfigTool
        DESTDIR = $$PWD/../../../cn_hqclient_lib_qt/linux64

        # 仅在 macOS 下执行复制操作
        macx: {
            QMAKE_POST_LINK += cp -f $$DESTDIR/libConfigTool.dylib $$DESTDIR/QLMain.app/Contents/MacOS/
        }
    }
    else: CONFIG(debug, debug|release): {
        TARGET = ConfigToolD
        DESTDIR = $$PWD/../../../cn_hqclient_lib_qt/linux64

        # 仅在 macOS 下执行复制操作
        macx: {
            QMAKE_POST_LINK += cp -f $$DESTDIR/ConfigToolD.dylib $$DESTDIR/QLMain.app/Contents/MacOS/
        }
    }

    # 当模板为lib时，修改输出路径
    CONFIG(release, debug|release): {
    LIBS += \
        -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput -lUtil \
        -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput -lBasicFun
    }
    else: CONFIG(debug, debug|release): {
    LIBS += \
        -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput -lUtilD \
        -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput -lBasicFunD
    }
}

win32 {
    CONFIG(release, debug|release): TARGET = ConfigTool
    CONFIG(debug, debug|release):   TARGET = ConfigToolD
    contains(QMAKE_TARGET.arch, x86_64) :   DESTDIR = $$PWD/../../../cn_hqclient_lib_qt/win64
    else :                                  DESTDIR = $$PWD/../../../cn_hqclient_lib_qt/win32

    # 当模板为lib时，修改输出路径
    CONFIG(release, debug|release): {
        contains(QMAKE_TARGET.arch, x86_64) :   LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64   -lUtil
        else :                                  LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win     -lUtil
    }
    else: CONFIG(debug, debug|release): {
        contains(QMAKE_TARGET.arch, x86_64) :   LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64   -lUtilD
        else :                                  LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win     -lUtilD
    }
    CONFIG(release, debug|release): {
        contains(QMAKE_TARGET.arch, x86_64) :   LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64   -lBasicFun
        else :                                  LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win     -lBasicFun
    }
    else: CONFIG(debug, debug|release): {
        contains(QMAKE_TARGET.arch, x86_64) :   LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64   -lBasicFunD
        else :                                  LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win     -lBasicFunD
    }
}

message("ConfigTool->OUT_PWD: $$OUT_PWD")
message("ConfigTool->PWD: $$PWD")
message("ConfigTool->DESTDIR: $$DESTDIR")


INCLUDEPATH += \
    ../../../cn_hqclient_include_qt \
    ../../../cn_hqclient_include_qt/UtilInclude \
    ../../../cn_hqclient_include_qt/MarketInclude

SOURCES += \
    IndexConfigDlg.cpp \
    configtool.cpp \
    cstatusbarindexsetdialog.cpp \
    coptionsetdlg.cpp \
    csheetblock.cpp \
    csheetindexset.cpp \
    csheetinfoset.cpp \
    csheetnotifyset.cpp \
    csheetstatusbarindexset.cpp \
    csheetsysset.cpp \
    csysconfigdlg.cpp \
    cwarningadddatadlg.cpp \
    cwarningsetdlg.cpp

HEADERS += \
    ../../../cn_hqclient_include_qt/configtool.h \
    IndexConfigDlg.h \
    cstatusbarindexsetdialog.h \
    coptionsetdlg.h \
    csheetblock.h \
    csheetindexset.h \
    csheetinfoset.h \
    csheetnotifyset.h \
    csheetstatusbarindexset.h \
    csheetsysset.h \
    csysconfigdlg.h \
    cwarningadddatadlg.h \
    cwarningsetdlg.h

# Default rules for deployment.
unix {
    target.path = $$[QT_INSTALL_PLUGINS]/generic
}
!isEmpty(target.path): INSTALLS += target

win32: {
    contains(QMAKE_TARGET.arch, x86_64) {
        CONFIG(debug, debug|release):   LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win64 -lCSpdLogD
        CONFIG(release, debug|release): LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win64 -lCSpdLog
    } else {
        CONFIG(debug, debug|release):   LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win32 -lCSpdLogD
        CONFIG(release, debug|release): LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win32 -lCSpdLog
    }
}

unix: {
    macx: {
        # MacOS
        CONFIG(release, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/mac64/ -lCSpdLog
        CONFIG(debug, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/mac64/ -lCSpdLogD
    } else {
        # Linux
        CONFIG(release, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/linux64 -lCSpdLog
        CONFIG(debug, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/linux64 -lCSpdLogD
    }
}

FORMS += \
    CSheetBlock.ui \
    CSheetSysSet.ui \
    CSysConfigDlg.ui \
    cindexconfigdlg.ui \
    coptionsetdlg.ui \
    csheetindexset.ui \
    csheetinfoset.ui \
    csheetnotifyset.ui \
    csheetstatusbarindexset.ui \
    cwarningadddatadlg.ui \
    cwarningsetdlg.ui
