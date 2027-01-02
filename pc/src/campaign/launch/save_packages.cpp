// save_packages.cpp -- asks for each changed package of the editor whether it shall be saved
#include "../core/containers.h"
#include "../core/app_text.h"
#include "../core/platform_windows.h"
#include "../engine/engine.h"
#include "../object/object_iterator.h"
#include "../object/package.h"

#define OFN_OVERWRITEPROMPT 0x00000002
#define OFN_HIDEREADONLY 0x00000004
#define OFN_NOCHANGEDIR 0x00000008

struct OPENFILENAMEA {
    DWORD lStructSize;
    HWND hwndOwner;
    HINSTANCE hInstance;
    LPCSTR lpstrFilter;
    LPSTR lpstrCustomFilter;
    DWORD nMaxCustFilter;
    DWORD nFilterIndex;
    LPSTR lpstrFile;
    DWORD nMaxFile;
    LPSTR lpstrFileTitle;
    DWORD nMaxFileTitle;
    LPCSTR lpstrInitialDir;
    LPCSTR lpstrTitle;
    DWORD Flags;
    WORD nFileOffset;
    WORD nFileExtension;
    LPCSTR lpstrDefExt;
    LONG lCustData;
    void *lpfnHook;
    LPCSTR lpTemplateName;
};

extern "C" __declspec(dllimport) BOOL __stdcall GetSaveFileNameA(OPENFILENAMEA *);

// FAKEMATCH: the functions of the launcher that stand in front of this one and use strings and iterators. The
// compiler leaves their functions as calls once it has met them outside. The name is invented.
#pragma inline_depth(0)
FString CopyPackageName(FObjectIterator &It, const FString &Name)
{
    FString Result(Name);
    ++It;
    Result = Name;
    return Result;
}
#pragma inline_depth()

// SaveChangedPackages: offers to save every package that has been changed, apart from the level itself. The name is
// that of the main loop's file, invented.
UBOOL SaveChangedPackages(UEngine *Engine)
{
    for (TObjectIterator<UPackage> It; It; ++It) {
        if (!It->GetOuter() && It->bDirty && appStrcmp(*It->Name, L"MyLevel")
            && appMsgf(AppMsgType_YesNo, L"The package '%s' has been changed and needs to be saved.  Save it now?",
                       It->GetName())) {
            TCHAR File[4096] = L"";
            OPENFILENAMEA Dialog;
            appMemzero(&Dialog, sizeof(Dialog));
            Dialog.lStructSize = sizeof(Dialog);
            Dialog.hwndOwner = 0;
            Dialog.lpstrFile = (LPSTR)File;
            Dialog.nMaxFile = sizeof(File);
            Dialog.lpstrFilter = "Packages (*.*)\0*.*\0\0";
            Dialog.lpstrDefExt = "";
            Dialog.lpstrTitle = "Save Dirty Package";
            Dialog.Flags = OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT;
            if (GetSaveFileNameA(&Dialog))
                Engine->Exec(*FString::Printf(L"OBJ SAVEPACKAGE PACKAGE=\"%s\" FILE=\"%s\"", It->GetName(),
                                              appFromAnsi((ANSICHAR *)File)), *GLog);
        }
    }
    return 1;
}
