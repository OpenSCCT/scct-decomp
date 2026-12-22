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

// The core pools its literals and the window code does not, so the pooled ones are named here.
extern const TCHAR FArrayAddTag[];
extern const TCHAR FArrayTag[];

// FAKEMATCH: the original is TArray::AddItem with FArray::Add expanded by the link.
inline void AddChild(TArray<FTreeItem *> &A, FTreeItem *Item)
{
    INT Index = A.ArrayNum;
    if ((A.ArrayNum += 1) > A.ArrayMax) {
        A.ArrayMax = A.ArrayNum + 3 * A.ArrayNum / 8 + 32;
        if (!A.Data)
            A.Data = GMalloc->Malloc(A.ArrayMax * sizeof(FTreeItem *), FArrayAddTag);
        else
            A.Data = GMalloc->Realloc(A.Data, A.ArrayMax * sizeof(FTreeItem *), FArrayTag);
    }
    A(Index) = Item;
}

// FAKEMATCH: the original is the plain template. The link expands this destructor;
// __forceinline stands for that choice.
template <> __forceinline TArray<FPreferencesInfo>::~TArray()
{
    Remove(0, ArrayNum);
}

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
            if (appStricmp(*NewPrefs(i).Class, L""))
                AddChild(Children, new(L"FObjectConfigItem") FObjectConfigItem(OwnerProperties,
                    this, *NewPrefs(i).Caption, *NewPrefs(i).Class, NewPrefs(i).Immediate,
                    NewPrefs(i).Category.Index));
            else
                AddChild(Children, new(L"FConfigItem") FConfigItem(NewPrefs(i), OwnerProperties,
                    this));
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
