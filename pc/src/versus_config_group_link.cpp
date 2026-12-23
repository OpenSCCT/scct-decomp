// versus_config_group_link.cpp -- what building a heading's lines calls, linked in as context
//
// The bodies follow the units object-get-preferences, versus-vd-6260, versus-vd-6140 and
// versus-config-item-constructor. Never a unit of its own; noinline stands for the callers this
// link does not have.
#include "versus_config_group_item.h"

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

extern TArray<FPreferencesInfo> GObjPreferences;
void CacheDrivers(UBOOL bForceRefresh);

inline FPreferencesInfo::~FPreferencesInfo() {}

// FPreferencesInfo::FPreferencesInfo
__declspec(noinline) FPreferencesInfo::FPreferencesInfo(const FPreferencesInfo &Other)
    : Caption(Other.Caption), ParentCaption(Other.ParentCaption), Class(Other.Class),
      Category(Other.Category), Immediate(Other.Immediate)
{
}

// FAKEMATCH: the original is TArray<FPreferencesInfo>, whose Empty (0x1f0b0, the unit
// versus-vd-1f0b0) is called out of line. The class only gives that body a place.
class FPreferencesArray : public TArray<FPreferencesInfo> {
public:
    void Empty(INT Slack);
};

__declspec(noinline) void FPreferencesArray::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FPreferencesInfo();
    FArray::Empty(sizeof(FPreferencesInfo), Slack);
}

// GetPreferences
__declspec(noinline) void GetPreferences(TArray<FPreferencesInfo> &Results, const TCHAR *Category,
    UBOOL bForceRefresh)
{
    CacheDrivers(bForceRefresh);
    static_cast<FPreferencesArray &>(Results).Empty(0);
    for (INT i = 0; i < GObjPreferences.Num(); i++)
        if (!appStricmp(*GObjPreferences(i).ParentCaption, Category))
            new (Results) FPreferencesInfo(GObjPreferences(i));
}

// FConfigItem::FConfigItem
__declspec(noinline) FConfigItem::FConfigItem(const FPreferencesInfo &InPrefs,
    WPropertiesBase *InOwnerProperties, FTreeItem *InParent)
    : FHeaderItem(InOwnerProperties, InParent), Prefs(InPrefs)
{
}

// FObjectConfigItem::FObjectConfigItem
__declspec(noinline) FObjectConfigItem::FObjectConfigItem(WPropertiesBase *InOwnerProperties,
    FTreeItem *InParent, const TCHAR *InCaption, const TCHAR *InClassName,
    UBOOL InImmediate, FName InCategory)
    : FPropertyItemBase(InOwnerProperties, InParent, InCaption, CPF_Config),
      ClassName(InClassName), Category(InCategory), Class(0), Failed(0), Immediate(InImmediate)
{
}
