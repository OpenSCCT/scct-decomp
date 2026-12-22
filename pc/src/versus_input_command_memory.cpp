// versus_input_command_memory.cpp -- the memory a key binding's text command takes
#include "versus_core_base.h"

class UInput;
class UObject;

// The archive's first slots.
class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Length);
    virtual void SerializeBits(void *Data, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD Num, DWORD Max);
};

// A step of a compiled binding that holds a line of text: "OnRelease" and "Console". Retail
// names neither class and uses one copy of this function for both; the names are invented.
class FTextCommand {
public:
    virtual ~FTextCommand();
    virtual void Execute(UInput *Input);
    virtual void SetAxisValue(float Value);
    virtual void CountMemory(FArchive &Ar);

    FString Text;
};

// FTextCommand::CountMemory: the command, then its text with the terminator.
void FTextCommand::CountMemory(FArchive &Ar)
{
    Ar.CountBytes(sizeof(*this), sizeof(*this));
    Ar.CountBytes((Text.Len() + 1) * sizeof(TCHAR), (Text.Len() + 1) * sizeof(TCHAR));
}
