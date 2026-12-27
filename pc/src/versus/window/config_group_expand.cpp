// config_group_expand.cpp -- the lines below a heading of the configuration window

#include "config_group_item.h"

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FString::~FString. The body follows the unit versus-fstring-destructor.
inline FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// This text lies in writable data, apart from the pooled literals.
TCHAR NoClass[] = L"";

// FConfigItem::Expand: one line for every registered preference whose parent is this heading,
// unless a line of that caption is there already.
void FConfigItem::Expand()
{
    TArray<FPreferencesInfo> NewPrefs;
    GetPreferences(NewPrefs, *Prefs.Caption, 0);
    for (INT i = 0; i < NewPrefs.Num(); i++) {
        INT j;
        for (j = 0; j < Children.Num(); j++)
            if (!appStricmp(*Children(j)->GetCaption(), *NewPrefs(i).Caption))
                break;
        if (j == Children.Num()) {
            if (appStricmp(*NewPrefs(i).Class, NoClass))
                Children.AddItem(new(L"FObjectConfigItem") FObjectConfigItem(OwnerProperties,
                    this, *NewPrefs(i).Caption, *NewPrefs(i).Class, NewPrefs(i).Immediate,
                    NewPrefs(i).Category));
            else
                Children.AddItem(new(L"FConfigItem") FConfigItem(
                    NewPrefs(i), OwnerProperties, this));
        }
    }
    FTreeItem::Expand();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_Expand(FConfigItem *Item)
{
    Escape(&GMalloc);
    Item->FConfigItem::Expand();
}

// The link reads the functions below as context. Other sources record them.

// operator new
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

// FPreferencesArray::Empty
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
