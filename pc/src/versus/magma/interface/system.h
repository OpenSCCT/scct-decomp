// system.h -- what the engine supplies to the Magma library
//
// Class and member names are invented; they follow their roles.
#ifndef VERSUS_MAGMA_INTERFACE_SYSTEM_H
#define VERSUS_MAGMA_INTERFACE_SYSTEM_H

#include "../magma_globals.h"

class FArchive;

// A menu file, read through the engine's file manager. Vtable at VA 0x10c0330c.
class FMagmaStream : public MgmStream {
public:
    FMagmaStream() : Archive(0) {}
    virtual ~FMagmaStream();
    virtual bool Open(const char *Path);
    virtual void Read(void *Buffer, INT Bytes);
    virtual INT GetSize();

    FArchive *Archive;
};

// Vtable at VA 0x10c03480.
class FMagmaHost : public MgmHost {
public:
    virtual MgmStream *CreateStream();
};

// Vtable at VA 0x10c034a0.
class FMagmaContentFactory : public MgmContentFactory {
public:
    virtual MgmContent *CreateImage();
    virtual MgmMaterial *CreateMaterial();
    virtual const TCHAR *LocalizeText(const TCHAR *Section, const TCHAR *Key);
};

// Vtable at VA 0x10c034c0.
class FMagmaFontFactory : public MgmFontFactory {
public:
    virtual MgmFontBase *Create(INT Kind);
};

// Vtable at VA 0x10c032f8.
class FMagmaSoundPlayer : public MgmSoundPlayer {
public:
    virtual void PlaySound(INT Sound);
};

#endif
