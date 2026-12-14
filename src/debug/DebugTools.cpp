#include "DebugTools.h"

#define UNICODE
#define _UNICODE

#ifdef _WIN32
#include <eh.h>
#include <windows.h>
#include "BugTrap.h"
#else
#error BugTrap are windows library
#endif

#include <string>

void UnhandledExceptionsTool::setup(const QString& reportOutputDirName)
{
    BT_InstallSehFilter();
    BT_SetFlags(BTF_DETAILEDMODE | BTF_ATTACHREPORT | BTF_SCREENCAPTURE | BTF_SHOWADVANCEDUI);
    BT_SetActivityType(BTA_SAVEREPORT);
    BT_SetReportFormat(BTRF_XML);
    BT_SetReportFilePath(reportOutputDirName.toStdWString().c_str());
    BT_SetTerminate();
}

void UnhandledExceptionsTool::addFileToSavelist(const QString& filename)
{
    BT_AddLogFile(filename.toStdWString().c_str());
}
