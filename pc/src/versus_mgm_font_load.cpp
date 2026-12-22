// versus_mgm_font_load.cpp -- loads a Magma font from its file

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// Class and member names are invented.

// Where a font is read from.
class MgmReader {
public:
    virtual ~MgmReader();
    virtual bool Open(const char *Path);
    virtual void Close();
    virtual void Read(void *Buffer, INT Bytes);
};

// What the program around the library supplies.
class MgmHostObject {
public:
    virtual void VirtualSlot0();
    virtual MgmReader *CreateReader();
};

MgmHostObject *GetMgmHost();

// A named part of a package.
class MgmResource {
public:
    virtual ~MgmResource();
    void SetName(const char *InName);

protected:
    INT References;
    char Name[0x40];
};

class MgmFont : public MgmResource {
public:
    virtual ~MgmFont();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual bool CreateTextures();
    virtual bool LoadPages(const char *Folder, INT Set);

    bool Load(const char *Folder, const char *InName, INT Set);
    bool Read(MgmReader *Reader, INT &Version);
    void ReleasePageData();

private:
    BYTE unk_48[0x468 - 0x48];
    _WORD *PageWidths;
    _WORD *PageHeights;
    BYTE PageCount;
    BYTE **PageData;
};

// MgmFont::Load
bool MgmFont::Load(const char *Folder, const char *InName, INT Set)
{
    if (Folder && InName) {
        SetName(InName);
        MagmaString Path = MagmaString(Folder) + InName + ".mft";
        MgmReader *Reader = GetMgmHost()->CreateReader();
        if (!Reader)
            return false;
        if (!Reader->Open(Path.c_str())) {
            delete Reader;
            return false;
        }
        INT Version = 0;
        if (!Read(Reader, Version)) {
            Reader->Close();
            delete Reader;
            return false;
        }
        Reader->Close();
        delete Reader;
        if (Version >= 130 && !LoadPages(Folder, Set))
            return false;
        if (!CreateTextures())
            return false;
        ReleasePageData();
        return true;
    }
    return false;
}
