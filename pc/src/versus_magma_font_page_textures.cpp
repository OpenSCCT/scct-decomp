// versus_magma_font_page_textures.cpp -- finds the engine textures of a Magma font's pages
//
// Class and member names of the Magma library are invented; they follow their roles.
#include "versus_build.h"
#include "versus_app_from_ansi.h"
#include "versus_magma_text.h"
#include "versus_magma_font.h"
#include "versus_mgm_files.h"

inline void *operator new[](unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

class UClass;
class UPackageMap;

class UObject {
public:
    virtual ~UObject();

    UBOOL IsA(UClass *SomeBase) const;
    void ClearFlags(DWORD Flags) { ObjectFlags &= ~Flags; }

    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName,
                                     const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox);

    BYTE unk_4[0x18];
    DWORD ObjectFlags;                          // 0x1c
    BYTE unk_20[4];
    UClass *Class;                              // 0x24
};

class UClass : public UObject {
public:
    UClass *SuperField;                         // 0x28
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class UTexture : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }

    static UClass PrivateStaticClass;
};

template <class T>
T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? (T *)Object : 0;
}

// FMagmaFont::LoadPages
// The pages are the textures <package>_mgm.Fonts.<font>_<page>.
// FAKEMATCH: the original is this body without the constant condition (guess). It only lowers the
// weight of the first stream's constructor, which retail calls and this build otherwise expands.
bool FMagmaFont::LoadPages(const char *Folder, MgmPackage *Package)
{
    if (1) {
        MagmaStringStream PackageName;
        PackageName << Package->Name << "_mgm";

        MagmaString FontName(Name);
        for (MagmaString::iterator It = FontName.begin(); It != FontName.end(); It++) {
            char &Letter = *It;
            if (Letter == ' ')
                Letter = '_';
        }

        Textures = new UTexture *[PageCount];
        if (!Textures)
            return false;

        for (INT i = 0; i < PageCount; i++) {
            PageData[i] = 0;
            Textures[i] = 0;
            MagmaStringStream Path;
            Path << PackageName.str() << ".Fonts." << FontName << '_' << i;
            Textures[i] = Cast<UTexture>(UObject::StaticLoadObject(UTexture::StaticClass(), 0,
                appAnsiToText(Path.str().c_str(), 0), 0, 2, 0));
            if (Textures[i])
                Textures[i]->ClearFlags(0x800);
        }
    }
    return true;
}
