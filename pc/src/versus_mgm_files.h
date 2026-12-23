// versus_mgm_files.h -- a loaded Magma menu file and what it owns
//
// Class and member names are invented unless a comment says otherwise.
#ifndef VERSUS_MGM_FILES_H
#define VERSUS_MGM_FILES_H

#include "versus_mgm_areas.h"
#include "versus_mgm_fonts.h"
#include <map>
#include "versus_mgm_memory.h"

// A named rectangle of a texture. 0x2c bytes; vtable at VA 0x10bf0df4.
class MgmMaterial : public MgmInterface {
public:
    MgmMaterial();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Load(MgmPackage *Package, const char *Directory, const char *FileName) = 0;

    // Told when the package's default material changes.
    virtual void ChangeDefaultMaterial(MgmMaterial *NewDefault, MgmMaterial *OldDefault) = 0;
    virtual MgmPoint GetSize() = 0;

    void LoadFile(MgmPackage *Package, const char *Directory, const char *FileName)
    {
        Load(Package, Directory, FileName);
    }
    MgmId GetId() const;
    void SetName(const char *InName);
    void SetRegion(const MgmImageRegion &InRegion) { Region = InRegion; }
    FLOAT GetWidthScale();
    FLOAT GetHeightScale();
    FLOAT GetLeftScale();
    FLOAT GetTopScale();

    // From a coordinate in the image to one in the texture that holds it.
    FLOAT MapLeft(FLOAT U) { return GetLeftScale() + U; }
    FLOAT MapTop(FLOAT V) { return GetTopScale() + V; }
    FLOAT MapWidth(FLOAT UL) { return GetWidthScale() * UL; }
    FLOAT MapHeight(FLOAT VL) { return GetHeightScale() * VL; }

    MagmaString Name;
    MgmId Id;
    MgmImageRegion Region;
};

typedef MgmReference<MgmFontBase> MgmFontReference;

typedef std::vector<MgmArea *, MagmaAllocator<MgmArea *> > MgmAreaVector;
typedef std::vector<MgmMaterial *, MagmaAllocator<MgmMaterial *> > MgmMaterialVector;
class MgmFontVector
    : public std::vector<MgmFontReference, MagmaAllocator<MgmFontReference> > {};
typedef std::map<MagmaString, MgmFontBase *, std::less<MagmaString>,
    MagmaAllocator<std::pair<const MagmaString, MgmFontBase *> > > MgmFontMap;

// The areas, materials and fonts of one menu file. 0x64 bytes; vtable at VA 0x10bf0f48.
class MgmPackage : public MgmInterface {
public:
    MgmPackage(const MagmaString &InName);
    virtual ~MgmPackage();
    virtual void Accept(MgmVisitor &Visitor);

    short GetPageWidth() const { return PageWidth; }
    short GetPageHeight() const { return PageHeight; }
    void SetName(const MagmaString &InName) { Name = InName; }
    void SetPageSize(short InWidth, short InHeight)
    {
        PageWidth = InWidth;
        PageHeight = InHeight;
    }
    void SetDefaultMaterial(MgmMaterial *Material);
    void AddArea(MgmArea *Area);
    void AddFont(const MgmFontReference &Font) { Fonts.push_back(Font); }
    void AddFontSubstitute(const char *Replaced, MgmFontBase *Font);
    MgmArea *FindArea(MgmId Id);
    MgmMaterial *FindMaterial(MgmId Id);
    MgmMaterial *GetMaterial(const char *MaterialName);
    MgmMaterial *FindNamedMaterial(const char *MaterialName)
    {
        return FindMaterial(MgmNameId(MaterialName));
    }
    MgmFontBase *FindFontSubstitute(const char *Replaced);
    MgmFontBase *FindFont(const char *FontName);

    MgmAreaVector Areas;
    MgmMaterialVector Materials;
    MgmFontVector Fonts;
    MgmFontMap FontSubstitutes;
    MagmaString Name;
    MgmMaterial *DefaultMaterial;
    short PageWidth;
    short PageHeight;
};

// Makes an empty font of a given kind: an index into the library's name table 8.
class MgmFontFactory {
public:
    virtual MgmFontBase *Create(INT Kind);

    static void operator delete(void *Pointer) { MagmaFree(Pointer); }
};

// The library's cache of loaded fonts.
class MgmFontCache {
public:
    MgmFontCache(MgmFontFactory *InFactory);
    ~MgmFontCache();

    MgmFontBase *Create(INT Kind);
    void SetDirectory(const MagmaString &InDirectory);
    MgmFontReference Find(const char *Name);
    MgmFontReference Load(const char *Name, INT Kind, MgmPackage *Package);
    MgmFontReference Get(const char *Name, INT Kind, MgmPackage *Package);
    void RemoveUnused();
    INT GetCount() const { return Fonts.size(); }
    MgmFontReference GetFont(INT Index) { return Fonts[Index]; }

private:
    MgmFontVector Fonts;
    MgmFontFactory *Factory;
    MagmaString Directory;
};

MgmFontCache *GetMgmFontCache();

MgmPackage *FindMgmPackage(MgmPackageList &Packages, const char *Name);
MgmPackage *FindPackageOfFont(MgmPackageList &Packages, MgmPackage *First, MgmFontBase *Font);
MgmPackage *FindPackageOfMaterial(MgmPackageList &Packages, MgmPackage *First,
    MgmMaterial *Material);
MgmMaterial *FindMgmMaterial(MgmPackage *Package, const char *Name);
MgmArea *FindMgmArea(MgmPackage *Package, const char *Name);
MgmArea *FindMgmArea(MgmPackage *Package, MgmId Id);
MgmChild *FindMgmChild(MgmArea *Area, const char *Name);
MgmChild *FindMgmChild(MgmArea *Area, MgmId Id);

#endif
