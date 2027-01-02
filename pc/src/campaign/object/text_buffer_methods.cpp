// text_buffer_methods.cpp -- how a text buffer begins, how it is stored and how it ends
#include "../core/containers.h"
#include "../core/output_device.h"
#include "conditional_destroy.h"

FArchive &operator<<(FArchive &Ar, FString &Text);      // 0x3ce480

// Core.TextBuffer: 0x40 bytes (table at 0x11132a78).
// VIEW: part of UTextBuffer, to be joined with text_buffer.h. That header does not declare the destructor.
class UTextBuffer : public UObject, public FOutputDevice {
public:
    UTextBuffer(const TCHAR *Str = L"");
    virtual ~UTextBuffer();
    static void InternalConstructor(void *Place);

    void Serialize(FArchive &Ar);
    void Serialize(const TCHAR *Data, EName Event);     // adds a line to the text

    INT     Pos;            // where the editor stands
    INT     Top;
    FString Text;
};

// UTextBuffer::UTextBuffer (0x3dc7f0): a buffer with a text
UTextBuffer::UTextBuffer(const TCHAR *Str) : Text(Str) {}

// UTextBuffer::~UTextBuffer (0x3dc850)
UTextBuffer::~UTextBuffer()
{
    ConditionalDestroy();
}

// UTextBuffer::Serialize (0x3d9550)
void UTextBuffer::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << Pos << Top << Text;
}

// UTextBuffer::InternalConstructor (0x3dcd60): makes an empty buffer over memory that holds the defaults of the class
void UTextBuffer::InternalConstructor(void *Place)
{
    new(Place) UTextBuffer;
}
