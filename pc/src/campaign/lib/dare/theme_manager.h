// theme_manager.h -- where the source of the theme manager took the tool lock
#ifndef CAMPAIGN_LIB_DARE_THEME_MANAGER_H
#define CAMPAIGN_LIB_DARE_THEME_MANAGER_H

extern "C" {
#include "sndthread.h"
}

// __FILE__ of the original translation unit.
#define THEME_MANAGER_FILE \
    "\\build\\splintercellx-pc\\patch\\SplinterCell2\\technology-group\\sound\\dare\\private" \
    "\\engine\\common\\src\\sndthememanager.cpp"

#define ENTER_TOOL_LOCK(line)                                                                      \
    do {                                                                                           \
        EnterCriticalSectionTool_();                                                               \
        MouchardThreadTool(THEME_MANAGER_FILE, line);                                              \
    } while (0)

#endif
