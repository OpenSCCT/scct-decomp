// notify_hook.h -- FNotifyHook, told by the property windows about edits
#ifndef CAMPAIGN_CORE_NOTIFY_HOOK_H
#define CAMPAIGN_CORE_NOTIFY_HOOK_H

#include "../../unreal_types.h"

class FNotifyHook {
public:
    virtual void NotifyDestroy(void *Source);
    virtual void NotifyPreChange(void *Source);
    virtual void NotifyPostChange(void *Source);
    virtual void NotifyExec(void *Source, const TCHAR *Command);
};

#endif // CAMPAIGN_CORE_NOTIFY_HOOK_H
