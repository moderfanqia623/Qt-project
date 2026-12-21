
#include "configtool.h"
#include "csysconfigdlg.h"
#include "cstatusbarindexsetdialog.h"

Configtool::Configtool()
{
}

void Configtool::ExecModelSysConfigDlg(quint32 command)
{
    CSysConfigDlg sysConfigDlg;
    sysConfigDlg.setIdCommand(command);
    sysConfigDlg.exec();
}

// Open the standalone status-bar index settings dialog.
void Configtool::ExecStatusBarIndexSetDlg(QWidget* parent)
{
    CStatusBarIndexSetDialog dlg(parent);
    dlg.exec();
}
