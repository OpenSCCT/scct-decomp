// versus_text_buffer_link.cpp -- saves a text buffer and makes one from a text file

#include "versus_text_buffer.h"

// The link passes the archive in eax and the string in ebx.
FArchive &operator<<(FArchive &Ar, FString &String);

extern const TCHAR Text_Empty[];        // L"", at 0x10c9263c

// UTextBuffer::Serialize
void UTextBuffer::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar.Serialize(&Pos, sizeof(Pos));
    Ar.Serialize(&Top, sizeof(Top));
    Ar << Text;
}

// UTextBufferFactory::FactoryCreateText
UObject *UTextBufferFactory::FactoryCreateText(void *Level, UClass *Class, UObject *InOuter,
                                               FName InName, DWORD InFlags, UObject *Context,
                                               const TCHAR *Type, const TCHAR *&Buffer,
                                               const TCHAR *BufferEnd, FOutputDevice *Warn)
{
    UTextBuffer *Result = new(InOuter, InName, InFlags) UTextBuffer(Text_Empty);
    Result->Text = Buffer;
    return Result;
}
