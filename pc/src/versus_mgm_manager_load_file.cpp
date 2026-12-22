// versus_mgm_manager_load_file.cpp -- loads a menu file and gives it to the Magma manager

#include "versus_magma_library.h"
#include <memory>

// Class and member names are invented; they follow the roles.

class MgmFileReader;

// The object the manager owns: a menu file, with the canvas size its pages were laid out for.
class MgmLayoutFile {
public:
    virtual ~MgmLayoutFile();
    virtual void Accept(MgmFileReader &Reader);

    short GetPageWidth() const { return PageWidth; }
    short GetPageHeight() const { return PageHeight; }

    DWORD unk_04[23];
    short PageWidth;                            // 0x60
    short PageHeight;                           // 0x62
};

typedef std::list<MgmLayoutFile *> MgmFileList;

// Fills a menu file's objects from its document. Only the slots used here are named; the vtable is
// at VA 0x10bf1730.
class MgmFileReader {
public:
    virtual ~MgmFileReader();
    virtual void ReaderSlot1();
    virtual void ReaderSlot2();
    virtual void ReaderSlot3();
    virtual void ReaderSlot4();
    virtual void ReaderSlot5();
    virtual void ReaderSlot6();
    virtual void ReaderSlot7();
    virtual void ReaderSlot8();
    virtual void ReaderSlot9();
    virtual void ReaderSlot10();
    virtual void ReaderSlot11();
    virtual void ReaderSlot12();
    virtual void ReaderSlot13();
    virtual void ReaderSlot14();
    virtual void ReaderSlot15();
    virtual void ReaderSlot16();
    virtual void ReaderSlot17();
    virtual void ReaderSlot18();
    virtual void ReaderSlot19();
    virtual void ReaderSlot20();
    virtual void ReaderSlot21();
    virtual void ReaderSlot22();
    virtual void ReaderSlot23();
    virtual void ReaderSlot24();
    virtual void ReaderSlot25();
    virtual void ReaderSlot26();
    virtual void ReaderSlot27();
    virtual void ReaderSlot28();
    virtual void ReaderSlot29();
    virtual void ReaderSlot30();
    virtual void ReaderSlot31();
    virtual void ReaderSlot32();
    virtual void ReaderSlot33();
    virtual void ReaderSlot34();
    virtual void ReaderSlot35();
    virtual void ReaderSlot36();
    virtual void ReaderSlot37();
    virtual void ReaderSlot38();
    virtual bool Load(const char *Name);
};

// Makes the library's objects.
class MgmObjectFactory {
public:
    MgmLayoutFile *CreateFile(const char *Name);
    MgmFileReader *CreateReader(MgmLayoutFile *File, const char *Directory, MgmFileList &Files);
};

MgmObjectFactory *GetMgmObjectFactory();

// The state pages draw with.
class MgmRenderState {
public:
    void SetCanvasSize(short Width, short Height)
    {
        CanvasWidth = Width;
        CanvasHeight = Height;
    }

    BYTE unk_00[0xac];
    short CanvasWidth;                          // 0xac
    short CanvasHeight;                         // 0xae
};

extern MgmRenderState *GMgmRenderState;

// The base of FMagmaManager.
class FMagmaManagerBase {
public:
    virtual ~FMagmaManagerBase();
    virtual MgmLayoutFile *LoadFile(const char *Directory, const char *Name);

    MgmFileList Files;
};

// FMagmaManagerBase::LoadFile
MgmLayoutFile *FMagmaManagerBase::LoadFile(const char *Directory, const char *Name)
{
    MgmLayoutFile *File = GetMgmObjectFactory()->CreateFile(Name);
    if (!File)
        return 0;

    std::auto_ptr<MgmFileReader> Reader(
        GetMgmObjectFactory()->CreateReader(File, Directory, Files));
    if (!Reader.get())
        return 0;
    if (!Reader->Load(Name))
        return 0;

    File->Accept(*Reader);
    Files.push_back(File);
    GMgmRenderState->SetCanvasSize(File->GetPageWidth(), File->GetPageHeight());
    return File;
}
