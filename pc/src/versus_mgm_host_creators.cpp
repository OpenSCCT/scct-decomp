// versus_mgm_host_creators.cpp -- the MGM library's default object makers behind host interfaces

#include "versus_magma_library.h"
#include <string.h>

// A 168-byte object, built from the three values its maker receives. Not identified further.
class MgmObject_2b5c90 {
public:
    MgmObject_2b5c90(DWORD Arg0, DWORD Arg1, DWORD Arg2);

private:
    DWORD unk_00[42];
};

// MgmDefaultHost_2a17c0: the class whose vtable is at 0x10bf0da4. The name is invented.
class MgmDefaultHost_2a17c0 {
public:
    virtual ~MgmDefaultHost_2a17c0();
    virtual MgmObject_2b5c90 *CreateObject(DWORD Arg0, DWORD Arg1, DWORD Arg2);
};

// MgmDefaultHost_2a17c0::CreateObject
MgmObject_2b5c90 *MgmDefaultHost_2a17c0::CreateObject(DWORD Arg0, DWORD Arg1, DWORD Arg2)
{
    return new MgmObject_2b5c90(Arg0, Arg1, Arg2);
}

// A 28-byte content holding an area link: its constructor is at 0x2a2870.
class MgmContent_2a2870 {
public:
    MgmContent_2a2870();

private:
    DWORD unk_00[7];
};

// CreateMgmContent_2a28c0
MgmContent_2a2870 *CreateMgmContent_2a28c0()
{
    return new MgmContent_2a2870;
}

// The library's own text content. Its allocation looks at the class name: a name with a
// backslash in it would get 0xe4 bytes. This one has none.
class MgmText {
public:
    MgmText();

    static void *operator new(unsigned int Bytes)
    {
        if (strchr("magma::Text", '\\'))
            Bytes = 0xe4;
        return MagmaMalloc(Bytes, 0);
    }
    static void operator delete(void *Pointer) { MagmaFree(Pointer); }

private:
    DWORD unk_00[7];
};

// CreateMgmText
MgmText *CreateMgmText()
{
    return new MgmText;
}
