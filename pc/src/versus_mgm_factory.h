// versus_mgm_factory.h -- what makes the Magma library's objects, and what reads them from a file
//
// Class and member names are invented unless a comment says otherwise.
#ifndef VERSUS_MGM_FACTORY_H
#define VERSUS_MGM_FACTORY_H

#include "versus_mgm_contents.h"
#include "versus_mgm_files.h"

// Fills a package from its file.
class MgmPackageReader : public MgmDefaultVisitor {
public:
    virtual ~MgmPackageReader() {}
    virtual bool Load(const char *FileName) = 0;
};

// Makes the objects that need the engine.
class MgmContentFactory {
public:
    virtual MgmContent *CreateImage();
    virtual MgmContent *CreateText();
    virtual MgmContent *CreateRectContent();
    virtual MgmMaterial *CreateMaterial();
    virtual const TCHAR *LocalizeText(const TCHAR *Section, const TCHAR *Key);
};

// Makes the readers of menu files. Vtable at VA 0x10bf0da4.
class MgmReaderFactory {
public:
    MgmReaderFactory();
    virtual ~MgmReaderFactory();
    virtual MgmPackageReader *CreateReader(MgmPackage *Package, const char *Directory,
        MgmPackageList &Packages);
    virtual INT ReaderSlot2(INT, INT, INT);
};

// Makes the actions a menu file names by kind. Vtable at VA 0x10c03464.
class MgmActionFactory {
public:
    virtual MgmAction *CreateAction(INT Kind);
    virtual MgmAction *CreateFrameAction();
    virtual MgmAction *CreateContinueAction();
    virtual MgmAction *CreateStopAction();
    virtual MgmAction *CreatePushPageAction();
    virtual MgmAction *CreatePopPageAction();
    virtual MgmAction *CreateSoundAction();
};

// Makes the library's objects from their stored kind. Vtable at VA 0x10bf0ccc.
class MgmObjectFactory {
public:
    MgmObjectFactory(MgmContentFactory *InContents, MgmReaderFactory *InReaders,
        MgmActionFactory *InActions);
    virtual ~MgmObjectFactory();

    MgmKeyframe *CreateKeyframe(INT Kind);
    MgmTimedKey *CreateTimedKey(INT Kind);
    MgmMaterial *CreateMaterial();
    MgmPackageReader *CreateReader(MgmPackage *Package, const char *Directory,
        MgmPackageList &Packages);
    MgmAction *CreateAction(INT Kind);
    MgmActionHandler *CreateHandler(INT Kind);
    const TCHAR *CreateText(const TCHAR *Section, const TCHAR *Key);
    MgmArea *CreateArea(INT Kind);
    MgmPackage *CreatePackage(const char *Name);
    MgmContent *CreateContent(INT Kind);
    MgmChild *CreateChild(INT Kind);

private:
    MgmContentFactory *Contents;
    MgmReaderFactory *Readers;
    MgmActionFactory *Actions;
};

extern MgmObjectFactory *GMgmObjectFactory;

MgmObjectFactory *GetMgmObjectFactory();

#endif
