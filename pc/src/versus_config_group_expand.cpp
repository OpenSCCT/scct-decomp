// versus_config_group_expand.cpp -- the lines below a heading of the configuration window
#include "versus_config_group_item.h"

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

// Retail keeps this text in writable data, apart from the pooled literals.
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
