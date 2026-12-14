#include "BugTrapUtils.h"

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


void initBugtrap()
{
    BT_InstallSehFilter();
    BT_SetFlags(BTF_DETAILEDMODE | BTF_ATTACHREPORT | BTF_SCREENCAPTURE);
    BT_SetActivityType(BTA_SHOWUI);
    BT_SetReportFormat(BTRF_XML);
    BT_SetTerminate();
}
