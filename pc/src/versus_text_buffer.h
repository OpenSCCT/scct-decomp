// versus_text_buffer.h -- the text buffer object and its factory
#ifndef VERSUS_TEXT_BUFFER_H
#define VERSUS_TEXT_BUFFER_H

#include "versus_object_archive.h"

// Core.TextBuffer
class UTextBuffer : public UObject, public FOutputDevice {
public:
    INT Pos;
    INT Top;
    FString Text;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UTextBuffer(const TCHAR *Str);
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags)
    {
        return StaticAllocateObject(StaticClass(), InOuter, InName, Flags, 0, GError, 0, 0);
    }
    void Serialize(FArchive &Ar);
    void Serialize(const TCHAR *Data, EName Event);
};

// Core.Factory. The names of the members and flags are guesses from their use here.
class UFactory : public UObject {
public:
    UClass *SupportedClass;
    BYTE unk_2c[0x54 - 0x2c];
    TArray<FString> Formats;
    DWORD bCreateNew : 1;
    DWORD unk_60_1 : 2;
    DWORD bText : 1;
};

// Core.TextBufferFactory
class UTextBufferFactory : public UFactory {
public:
    void StaticConstructor();
    UObject *FactoryCreateText(void *Level, UClass *Class, UObject *InOuter, FName InName,
                               DWORD InFlags, UObject *Context, const TCHAR *Type,
                               const TCHAR *&Buffer, const TCHAR *BufferEnd, FOutputDevice *Warn);
};

#endif // VERSUS_TEXT_BUFFER_H
