// versus_property_item_focus.h -- the property windows as FPropertyItem::OnItemSetFocus uses them
//
// A shorter form of versus_property_items.h and versus_property_classes.h, whose declarations and
// notes on names it follows. It is separate because recorded units are bound to those files, and
// this function needs what they lack: the constructors of the edit box and the track bar, a list
// box that is sorted on request, and UObject::IsA with its test for a null class, which decides
// where the link expands it.
#ifndef VERSUS_PROPERTY_ITEM_FOCUS_H
#define VERSUS_PROPERTY_ITEM_FOCUS_H

#include "versus_property_core.h"
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_notify_hook.h"
#include "versus_app_instance.h"
#include "versus_windows_gdi_types.h"
#include "versus_window_geometry.h"
#include "versus_window_delegate.h"

class UClass;
class UStruct;
class UEnum;
class UFunction;
class ULinkerLoad;

class UObject {
public:
    virtual ~UObject();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Destroy();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void PostEditChange();
    virtual void Virtual17();
    virtual UBOOL CallFunctionByName(const TCHAR *Text, FOutputDevice &Ar, UObject *Executor);
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();

    const TCHAR *GetName() const { return FName::Names(Name.Index)->Name; }
    FName GetFName() const { return Name; }
    UObject *GetOuter() const { return Outer; }
    UBOOL IsA(const UClass *Base) const;
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static TArray<UObject *> GObjObjects;

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    ULinkerLoad *_Linker;
    INT _LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};

class UField : public UObject {
public:
    virtual UClass *GetOwnerClass();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

class UProperty : public UField {
public:
    virtual void Virtual27();
    virtual void Virtual28();
    virtual UBOOL Identical(const void *A, const void *B);
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void ExportTextItem(TCHAR *Text, BYTE *Data, BYTE *Default, INT PortFlags);
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags);
    virtual UBOOL ExportText(INT Index, TCHAR *Text, BYTE *Data, BYTE *Delta, INT PortFlags);
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void DestroyValue(void *Dest);

    short ArrayDim;
    short ElementSize;
    DWORD PropertyFlags;
    FName Category;
    INT Offset;
    INT unk_40[2];
    UProperty *ConstructorLinkNext;
    INT unk_4c[3];

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UBoolProperty : public UProperty {
public:
    DWORD BitMask;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UByteProperty : public UProperty {
public:
    UEnum *Enum;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UIntProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UFloatProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UNameProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UObjectProperty : public UProperty {
public:
    UClass *PropertyClass;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UClassProperty : public UObjectProperty {
public:
    UClass *MetaClass;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UArrayProperty : public UProperty {
public:
    UProperty *Inner;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStructProperty : public UProperty {
public:
    UStruct *Struct;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStrProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UEnum : public UField {
public:
    TArray<FName> Names;
};

class UStruct : public UField {
public:
    UBOOL IsChildOf(const UStruct *SomeBase) const
    {
        for (const UStruct *Struct = this; Struct;
             Struct = static_cast<const UStruct *>(Struct->SuperField))
            if (Struct == SomeBase)
                return 1;
        return 0;
    }
    virtual UStruct *GetInheritanceSuper();

    UField *Children;
    INT unk_34[12];
    UProperty *ConstructorLink;
};

class UClass : public UStruct {
public:
    UClass *GetSuperClass() const { return static_cast<UClass *>(SuperField); }

    INT unk_68[8];
    DWORD ClassFlags;
    INT unk_8c;
    FName ClassConfigName;
    INT unk_94[6];
    TArray<BYTE> Defaults;
    INT unk_b8[13];
    TArray<FName> HideCategories;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    return !Base || Class->IsChildOf(Base);
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? static_cast<T *>(Object) : 0;
}

typedef unsigned __int64 QWORD;
typedef unsigned int UINT;
typedef long LONG;
typedef void *HANDLE;
typedef struct HWND__ *HWND;
typedef struct HMENU__ *HMENU;
typedef struct HINSTANCE__ *HINSTANCE;
struct tagCOPYDATASTRUCT;
typedef tagCOPYDATASTRUCT COPYDATASTRUCT;

#define WM_SETFONT 0x0030
#define TBM_SETRANGE 0x0406
#define TBM_SETTICFREQ 0x0414
#define TBS_AUTOTICKS 0x0001
#define ES_MULTILINE 0x0004
#define ES_AUTOVSCROLL 0x0040
#define ES_AUTOHSCROLL 0x0080
#define ES_READONLY 0x0800
#define DEFAULT_GUI_FONT 17
#define WS_EX_CLIENTEDGE 0x0200
#define WS_CHILD 0x40000000
#define WS_VISIBLE 0x10000000
#define WS_VSCROLL 0x00200000
#define CBS_DROPDOWNLIST 0x0003
#define CBS_SORT 0x0100

extern "C" {
__declspec(dllimport) HANDLE __stdcall GetStockObject(INT Object);
__declspec(dllimport) INT __stdcall MoveWindow(HWND Window, INT X, INT Y, INT Width, INT Height,
    INT bRepaint);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

class FArchive;
class FTreeItem;
class WControl;

#include "versus_window_tree_items.h"

inline void WWindow::MoveWindow(FRect Rect, UBOOL bRepaint)
{
    ::MoveWindow(hWnd, Rect.Min.X, Rect.Min.Y, Rect.Width(), Rect.Height(), bRepaint);
}

inline void WLabel::OpenWindow(UBOOL bVisible)
{
    WWindow *Parent = OwnerWindow;
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0), 0, 0, 0, 0,
        Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
    SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
}

inline void WEdit::OpenWindow(UBOOL bVisible, UBOOL bMultiline, UBOOL bReadOnly)
{
    WWindow *Parent = OwnerWindow;
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0,
        WS_CHILD | (bVisible ? WS_VISIBLE : 0) | ES_AUTOHSCROLL | ES_AUTOVSCROLL
            | (bMultiline ? ES_MULTILINE | WS_VSCROLL : 0) | (bReadOnly ? ES_READONLY : 0),
        0, 0, 0, 0, Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
    SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
}

inline void WTrackBar::OpenWindow(UBOOL bVisible)
{
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0,
        WS_CHILD | (bVisible ? WS_VISIBLE : 0) | (ManualTicks ? 0 : TBS_AUTOTICKS), 0, 0, 0, 0,
        *OwnerWindow, (HMENU)ControlId, (HINSTANCE)hInstance);
}

inline void WTrackBar::SetTicFreq(INT Frequency)
{
    SendMessageX(*this, TBM_SETTICFREQ, Frequency, 0);
}

inline void WTrackBar::SetRange(INT Low, INT High)
{
    SendMessageX(*this, TBM_SETRANGE, 1, (_WORD)Low | ((DWORD)(_WORD)High << 16));
}

inline void WComboBox::OpenWindow(UBOOL bVisible, UBOOL bSort)
{
    PerformCreateWindowEx(0, 0,
        WS_CHILD | WS_VSCROLL | CBS_DROPDOWNLIST | (bSort ? CBS_SORT : 0)
            | (bVisible ? WS_VISIBLE : 0),
        0, 0, 64, 384, *OwnerWindow, (HMENU)ControlId, (HINSTANCE)hInstance);
    SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
}

#include "versus_core_registry_object_info.h"

// Lists the registered classes of one kind.
void GetRegistryObjects(TArray<FRegistryObjectInfo> &Results, UClass *Class, UClass *MetaClass,
    UBOOL bForceRefresh);

// Looks a text up in the localization files.
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);
const TCHAR *Localize(const ANSICHAR *Section, const ANSICHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);

// Walks every live object of class T.
template <class T> class TObjectIterator {
public:
    TObjectIterator();
    TObjectIterator &operator++();
    operator UBOOL() { return Index < Objects->Num(); }
    T *operator*() { return static_cast<T *>((*Objects)(Index)); }
    T *operator->() { return static_cast<T *>((*Objects)(Index)); }

protected:
    TArray<UObject *> *Objects;
    INT Index;
};

template <class T> TObjectIterator<T>::TObjectIterator() : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

template <class T> TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
        && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
        ;
    return *this;
}

#endif // VERSUS_PROPERTY_ITEM_FOCUS_H
