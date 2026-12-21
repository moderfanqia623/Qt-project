QT += gui webenginewidgets webchannel svg

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TEMPLATE = lib
DEFINES += VIEW_LIBRARY
DEFINES += _QL_VIEW_DLL
DEFINES += UNICODE
CONFIG += c++17
CONFIG += precompile_header
PRECOMPILED_HEADER = ql_stdafx.h
# 禁止自动添加版本号后缀
CONFIG += plugin
#VERSION = 1.0.0

win32-msvc* {
    QMAKE_CXXFLAGS += -wd4819   # disable msvc 4819 warning
    #add by liuyc
    # reason：release编译时报错是（c7525：内嵌变量至少需要std;C++17）
    #       reportdef.h：inline const char* TVIEW_INI_PATH = "./usrcfg/tview.ini";
    #显式指定使用C++17标准，MSVC 2017 (15.7+) 开始支持此参数
    QMAKE_CXXFLAGS += /std:c++17
    #启用正确的 __cplusplus 宏定义。MSVC默认将 __cplusplus 定义为199711L（C++98），会正确报告为201703L（C++17）
    QMAKE_CXXFLAGS += /Zc:__cplusplus
    #禁用非标准兼容模式
    QMAKE_CXXFLAGS += /permissive-
    #add end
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
#生成pdb到目标路径下
# win32-msvc* {
#     # 生成调试信息
#     QMAKE_CXXFLAGS_RELEASE += /Zi
#     QMAKE_LFLAGS_RELEASE += /DEBUG
#     # 指定PDB输出路径（与可执行文件相同）
#     QMAKE_CXXFLAGS += /Fd$$DESTDIR/$$TARGET.pdb
#     QMAKE_LINK_FLAGS += /PDB:$$DESTDIR/$$TARGET.pdb
# }

unix {
    # 当模板为lib时，修改输出路径
    CONFIG(release, debug|release):{
        DESTDIR = $$PWD/../../../cn_hqclient_runenv_qt/hqoutput/View
        TARGET = View
        LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput -lUtil \
                -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput -lBasicFun \

        # 仅在 macOS 下执行复制操作
        macx: {
            QMAKE_POST_LINK += cp -f $$DESTDIR/libView.dylib $$PWD/../../../cn_hqclient_runenv_qt/hqoutput/QLMain.app/Contents/MacOS/View/
        }
    }
    else: CONFIG(debug, debug|release): {
        DESTDIR = $$PWD/../../../cn_hqclient_runenv_qt/hqoutput/View
        TARGET = ViewD
        LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput -lUtilD \
                -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput -lBasicFunD \

        # 仅在 macOS 下执行复制操作
        macx: {
            QMAKE_POST_LINK += cp -f $$DESTDIR/libViewD.dylib $$PWD/../../../cn_hqclient_runenv_qt/hqoutput/QLMain.app/Contents/MacOS/View/
        }
    }

    QMAKE_LFLAGS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput
}

win32 {
    # 当模板为lib时，修改输出路径
    CONFIG(release, debug|release):{
        contains(QMAKE_TARGET.arch, x86_64) :   DESTDIR = $$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64/View
        else :                                  DESTDIR = $$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win/View
        TARGET = View
        contains(QMAKE_TARGET.arch, x86_64) :   LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64   -lUtil
        else :                                  LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win     -lUtil
        contains(QMAKE_TARGET.arch, x86_64) :   LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64   -lBasicFun
        else :                                  LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win     -lBasicFun
        contains(QMAKE_TARGET.arch, x86_64) :   PRE_TARGETDEPS += $$PWD/../../../cn_hqclient_lib_qt/win64/ConfigTool.lib
        else :                                  PRE_TARGETDEPS += $$PWD/../../../cn_hqclient_lib_qt/win32/ConfigTool.lib
    }
    else: CONFIG(debug, debug|release): {
        contains(QMAKE_TARGET.arch, x86_64) :   DESTDIR = $$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64/View
        else :                                  DESTDIR = $$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win/View
        TARGET = ViewD
        contains(QMAKE_TARGET.arch, x86_64) :   LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64   -lUtilD
        else :                                  LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win     -lUtilD
        contains(QMAKE_TARGET.arch, x86_64) :   LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64   -lBasicFunD
        else :                                  LIBS += -L$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win     -lBasicFunD
        contains(QMAKE_TARGET.arch, x86_64) :   PRE_TARGETDEPS += $$PWD/../../../cn_hqclient_lib_qt/win64/ConfigToolD.lib
        else :                                  PRE_TARGETDEPS += $$PWD/../../../cn_hqclient_lib_qt/win32/ConfigToolD.lib
    }
    contains(QMAKE_TARGET.arch, x86_64) :   QMAKE_LFLAGS += /LIBPATH:"$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win64"
    else :                                  QMAKE_LFLAGS += /LIBPATH:"$$PWD/../../../cn_hqclient_runenv_qt/hqoutput-win"
}
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

message("View->OUT_PWD: $$OUT_PWD")
message("View->PWD: $$PWD")
message("View->DESTDIR: $$DESTDIR")

#目前qlnet和DataEngine没有开发完成，暂时不用
#../../Market/DataEngine/qlnet;..\..\Market\DataEngine;

INCLUDEPATH += \
    ../../../cn_hqclient_include_qt \
    ../../../cn_hqclient_include_qt/UtilInclude \
    ../../../cn_hqclient_include_qt/MarketInclude \
    ../BasicFun \
    ../ConfigTool

SOURCES += QLStaticTitle.cpp \
    AdvancedStrategy/COptAdvancedPriceDifView.cpp \
    AdvancedStrategy/COptAdvancedProbabilityGraphView.cpp \
    AdvancedStrategy/COptAdvancedProfitChart.cpp \
    AdvancedStrategy/COptAdvancedRiskIndex.cpp \
    CautionDlg.cpp \
    Commodity/CommodityMark.cpp \
    CommodityMix.cpp \
    DrawToolManage.cpp \
    EmbedTrade.cpp \
    IndexBar.cpp \
    OptCompliance.cpp \
    PanoramicSelfStock.cpp \
    PortfolioHedging/DlgDownload.cpp \
    PortfolioHedging/DlgPortfolioHedging.cpp \
    PortfolioHedging/PortfolioHedgingView.cpp \
    PublicView/PopupTrendView.cpp \
    PublicView/QLGrid.cpp \
    PublicView/QlScrollGrid.cpp \
    PublicView/QlSpinEdit.cpp \
    PublicView/TopEventView.cpp \
    PublicView/qlstyleditemdelegate.cpp \
	PublicView/CustomPopDialog.cpp \
    QBasePopDlg.cpp \
    QLCalendarCtrl.cpp \
    QLRptBlockBar.cpp \
    Q_BaseModelWnd.cpp \
    ProfiChart/profitchart.cpp \
    Q_ParamParser.cpp \
    QlTestView.cpp \
    SymbolSelector.cpp\
    Report/QLMenuSetDlg.cpp \
    Report/QLReportModel.cpp \
    Report/QLReportView.cpp \
    Report/RptCalc.cpp \
    Report/baseitemdelegate.cpp \
    Report/QLReportTDialog.cpp \
    Report/QLReportTView.cpp \
    Report/QLReportAdvancedTView.cpp \
    Report/orderpanel.cpp \
    Report/qlvixreportdialog.cpp \
    Report/vixreportmodel.cpp \
    Report/QLStockReportDialog.cpp\
    Report/QLStockReportModel.cpp\
    Report/QLStockReportView.cpp\
    RightView/CommodityMmp.cpp \
    RightView/CommoditySmallPrice.cpp \
    RightView/commoditydetail.cpp \
    RightView/commoditydetaildelegate.cpp \
    RightView/commodityfina.cpp \
    RightView/commodityinfo.cpp \
    RightView/commodityinfodelegate.cpp \
    RightView/commodityinfomodel.cpp \
    RightView/commoditymmpmodel.cpp \
    RightView/commodityoptindex.cpp \
    RightView/commodityoptprice.cpp \
    RightView/commodityrightview.cpp \
    RightView/commoditysmalltrend.cpp \
    RightView/mmpdelegate.cpp \
    Smart/SmartKB.cpp \
    Statistics/OptStatisticsDlg.cpp \
    Statistics/optstatisticssetdlg.cpp \
    Statistics/vixstatisticspanel.cpp \
    Tech/CommodityTech.cpp \
    Tech/DrawToolManageDlg.cpp \
    Tech/DrawToolManageEditDlg.cpp \
    Tech/DrawToolsDlg.cpp \
    Tech/InputTextDlg.cpp \
    Tech/OptDayHistoryTrendChartWidget.cpp \
    Tech/OptDayHistoryTrendDialog.cpp \
    Tech/OptDayHistoryTrendProvider.cpp \
    Tech/Q_CommodityTech.cpp \
    Tech/Q_TechModelWnd.cpp \
    Tech/Q_TechResultBar.cpp \
    Tech/Q_TechView.cpp \
    Tech/TechResultBar.cpp \
    Tech/TechView.cpp \
    Tech/Drawline.cpp \
    Tech/Drawline1.cpp \
    RptMenu/objectcombox.cpp \
    RptMenu/rptmenu.cpp \
    RptMenu/monbtns.cpp \
    RptMenu/TViewTopMenu.cpp \
    Trend/DynRltView.cpp \
    Trend/Q_CommodityTrend.cpp \
    Trend/Q_TrendModelWnd.cpp \
    Trend/Q_TrendView.cpp \
    WebView/QlWebView.cpp \
    WebView/QlWebWindow.cpp \
	WebView/QlPanoramaWebView.cpp \
    ZdfReport/ZdfDlg.cpp \
    ccautionoptiondlg.cpp \
    ql_stdafx.cpp \
    qlmenu.cpp \
    qlmsgboxdlg.cpp \
    qlpushbutton.cpp \
    sectorreportdlg.cpp \
    view.cpp \
   AdvancedStrategy/COptAdvTacView.cpp \
   AdvancedStrategy/COptAdvancedStrategyPublic.cpp \
   AdvancedStrategy/COptAdvancedStrategyPanel.cpp \
   AdvancedStrategy/COptAdvancedReportTPanel.cpp \
		AdvancedStrategy/COptAdvancedPreOpenList.cpp \
		AdvancedStrategy/COptAdvancedTradeDialog.cpp \
		AdvancedStrategy/COptAdvancedProbabilityGraph.cpp \
		AdvancedStrategy/COptAdvancedProfitGraph.cpp \
		AdvancedStrategy/COptAdvancedRiskList.cpp \
		AdvancedStrategy/COptAdvTacTradeDlg.cpp\
		AdvancedStrategy/COptAdvancedComboTrendDlg.cpp\
		AdvancedStrategy/COptAdvancedComboTrendTitle.cpp\
		AdvancedStrategy/CProgressDlg.cpp\
		BlockListItemWidget.cpp\
		BlockManagerDialog.cpp\
		RowActionDelegate.cpp\
		SelfSelectStock.cpp\
		StockTableModel.cpp\
		countinglineedit.cpp\
		customnamedialog.cpp\
		SelfSearchDlg.cpp\
		addbuttondelegate.cpp\
		inputdialog.cpp\
		ToastOverlay.cpp\
	  QLBlkAnalyzeRpt.cpp\
		CQLProgressDlg.cpp\
		QlPopupWebDlg.cpp\
		QlStockWebInfoView.cpp\
	MultiListRptView.cpp\
	HoverIconButton.cpp\

HEADERS += IncludeModuleDef.h \
    ../../../cn_hqclient_include_qt/FunctionObj.h \
    ../../../cn_hqclient_include_qt/QBaseView.h \
    ../../../cn_hqclient_include_qt/UtilInclude/BaseView.h \
    ../../../cn_hqclient_include_qt/UtilInclude/BaseWnd.h \
    ../../../cn_hqclient_include_qt/UtilInclude/DrawFun.h \
    ../../../cn_hqclient_include_qt/UtilInclude/QlBaseDlg.h \
    ../../../cn_hqclient_include_qt/UtilInclude/QlPageTab.h \
    ../../../cn_hqclient_include_qt/UtilInclude/QlPanel.h \
    ../../../cn_hqclient_include_qt/UtilInclude/qlprofile.h \
    ../../../cn_hqclient_include_qt/UtilInclude/QlWebWnd.h \
    AdvancedStrategy/COptAdvancedPriceDifView.h \
    AdvancedStrategy/COptAdvancedProbabilityGraphView.h \
    AdvancedStrategy/COptAdvancedProfitChart.h \
    AdvancedStrategy/COptAdvancedRiskIndex.h \
    CautionDlg.h \
    Commodity/CommodityMark.h \
    CommodityMix.h \
    DrawToolManage.h \
    EmbedTrade.h \
    IndexBar.h \
    OptCompliance.h \
    PanoramicSelfStock.h \
    PortfolioHedging/DlgDownload.h \
    PortfolioHedging/DlgPortfolioHedging.h \
    PortfolioHedging/PortfolioHedgingView.h \
    ProfiChart/profitchart.h \
    PublicView/PopupTrendView.h \
    PublicView/QlGrid.h \
    PublicView/QlScrollGrid.h \
    PublicView/QlSpinEdit.h \
    PublicView/TopEventView.h \
    PublicView/qlstyleditemdelegate.h \
	PublicView/CustomPopDialog.h \
    QBasePopDlg.h \
    QHeaderFile.h \
    QLCalendarCtrl.h \
    QLRptBlockBar.h \
    QLStaticTitle.h \
    Q_BaseModelWnd.h \
    Q_ParamParser.h \
    QlTestView.h \
	  SymbolSelector.h\
    Report/QLMenuSetDlg.h \
    Report/QLReportModel.h \
    Report/QLReportView.h \
    Report/RptCalc.h \
    Report/baseitemdelegate.h \
    Report/orderpanel.h \
    Report/qlvixreportdialog.h \
    Report/reportdef.h \
    Report/QLReportTDialog.h \
    Report/QLReportTView.h \
	Report/QLReportAdvancedTView.h \
    Report/vixreportmodel.h \
		Report/QLStockReportDialog.h\
		Report/QLStockReportModel.h\
		Report/QLReportFilterProxyModel.h\
		Report/QLStockReportView.h\
    RightView/CommodityMmp.h \
    RightView/CommoditySmallPrice.h \
    RightView/commoditydetail.h \
    RightView/commoditydetaildelegate.h \
    RightView/commodityfina.h \
    RightView/commodityinfo.h \
    RightView/commodityinfodelegate.h \
    RightView/commodityinfomodel.h \
    RightView/commoditymmpmodel.h \
    RightView/commodityoptindex.h \
    RightView/commodityoptprice.h \
    RightView/commodityrightview.h \
    RightView/commoditysmalltrend.h \
    RightView/mmpdelegate.h \
    RptMenu/monbtns.h \
    RptMenu/objectcombox.h \
    RptMenu/rptmenu.h \
    RptMenu/TViewTopMenu.h \
    Smart/SmartKB.h \
    Statistics/OptStatisticsDlg.h \
    Statistics/optstatisticssetdlg.h \
    Statistics/vixstatisticspanel.h \
    Tech/CommodityTech.h \
    Tech/CommodityTechPublic.h \
    Tech/DrawToolManageDlg.h \
    Tech/DrawToolManageEditDlg.h \
    Tech/DrawToolsDlg.h \
    Tech/InputTextDlg.h \
    Tech/OptDayHistoryTrendChartWidget.h \
    Tech/OptDayHistoryTrendDialog.h \
    Tech/OptDayHistoryTrendProvider.h \
    Tech/OptDayHistoryTrendTypes.h \
    Tech/Q_CommodityTech.h \
    Tech/Q_TechModelWnd.h \
    Tech/Q_TechResultBar.h \
    Tech/Q_TechView.h \
    Tech/TechResultBar.h \
    Tech/TechView.h \
    Tech/TechViewPublic.h \
    Tech/Drawline.h \
    Tech/Drawline1.h \
    Trend/DynRltView.h \
    Trend/Q_CommodityTrend.h \
    Trend/Q_DateDlg.h \
    Trend/Q_TrendModelWnd.h \
    Trend/Q_TrendView.h \
    TrendViewPublic.h \
    WebView/QlWebView.h \
    WebView/QlWebWindow.h \
	WebView/QlPanoramaWebView.h \
    ZdfReport/ZdfDlg.h \
    ccautionoptiondlg.h \
    ql_stdafx.h \
    qlmenu.h \
    qlmsgboxdlg.h \
    qlpushbutton.h \
    sectorreportdlg.h \
    view_global.h \
    view.h \
    IntelSysFace.h \
	AdvancedStrategy/COptAdvTacView.h \
	AdvancedStrategy/COptAdvancedStrategyPublic.h \
	AdvancedStrategy/COptAdvancedStrategyPanel.h \
	AdvancedStrategy/COptAdvancedReportTPanel.h \
	AdvancedStrategy/COptAdvancedPreOpenList.h \
	AdvancedStrategy/COptAdvancedTradeDialog.h \
	AdvancedStrategy/COptAdvancedProbabilityGraph.h \
	AdvancedStrategy/COptAdvancedProfitGraph.h \
	AdvancedStrategy/COptAdvancedRiskList.h \
	AdvancedStrategy/COptAdvTacTradeDlg.h\
	AdvancedStrategy/COptAdvancedComboTrendDlg.h\
	AdvancedStrategy/COptAdvancedComboTrendTitle.h\
	AdvancedStrategy/CProgressDlg.h\
 	BlockListItemWidget.h \
  BlockManagerDialog.h\
	RowActionDelegate.h\
	SelfSelectStock.h\
	StockTableModel.h\
	countinglineedit.h\
	customnamedialog.h\
	SelfSearchDlg.h\
	addbuttondelegate.h\
	inputdialog.h\
	ToastOverlay.h\
	CustomComboBox.h\
	QLBlkAnalyzeRpt.h\
	CQLProgressDlg.h\
	QlPopupWebDlg.h\
	QlStockWebInfoView.h\
	MultiListRptView.h\
	HoverIconButton.h\

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    ../../Resource.qrc


win32: {
    contains(QMAKE_TARGET.arch, x86_64) : {
        CONFIG(debug, debug|release):   LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win64     -lCSpdLogD
        CONFIG(release, debug|release): LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win64   -lCSpdLog

        CONFIG(debug, debug|release):   LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win64     -lDynIdxD
        CONFIG(release, debug|release): LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win64   -lDynIdx

        CONFIG(debug, debug|release):   LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win64     -lConfigToolD
        CONFIG(release, debug|release): LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win64   -lConfigTool
    } else {
        CONFIG(debug, debug|release):   LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win32     -lCSpdLogD
        CONFIG(release, debug|release): LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win32   -lCSpdLog

        CONFIG(debug, debug|release):   LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win32     -lDynIdxD
        CONFIG(release, debug|release): LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win32   -lDynIdx

        CONFIG(debug, debug|release):   LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win32     -lConfigToolD
        CONFIG(release, debug|release): LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/win32   -lConfigTool
    }
}

unix: {
    macx: {
        # MacOS
        CONFIG(release, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/mac64/ -lCSpdLog
        CONFIG(debug, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/mac64/ -lCSpdLogD

        CONFIG(release, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/mac64/ -lDynIdx
        CONFIG(debug, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/mac64/ -lDynIdxD

        CONFIG(release, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/mac64/ -lConfigTool
        CONFIG(debug, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/mac64/ -lConfigToolD

    } else {
        # Linux
        CONFIG(release, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/linux64 -lCSpdLog
        CONFIG(debug, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/linux64 -lCSpdLogD

        CONFIG(release, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/linux64 -lDynIdx
        CONFIG(debug, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/linux64 -lDynIdxD

        CONFIG(release, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/linux64 -lConfigTool
        CONFIG(debug, debug|release):LIBS += -L$$PWD/../../../cn_hqclient_lib_qt/linux64 -lConfigToolD
    }
}
FORMS += \
    Tech/DrawToolManageEditDlg.ui \
    Tech/InputTextDlg.ui \
    qlmsgboxdlg.ui \
	AdvancedStrategy/CProgressDlg.ui
