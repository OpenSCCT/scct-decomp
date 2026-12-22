// versus_gameservice_destructor.cpp -- UGameServiceSubsystem::~UGameServiceSubsystem
//
// The three arrays are ordinary TArray members. The link gives their destructors a convention of
// its own, with the array on the stack. Member names follow versus_gameservice.h; an unk_ member
// is known by its offset only. Of the element types only the size and the destructor matter here.
#include "versus_member_array_types.h"
#include "unreal_subsystem.h"

struct FGameServiceAccount {
    FString Name;
    FString Password;
    _WORD   Flags;
};
struct FGameServiceMatch { BYTE unk_0[0x414]; };
struct FGameServiceResult { BYTE unk_0[0x44]; };

// The second base of the class below, an interface. Its vtable pointer is at 0x28.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar) = 0;
};

// The base of UGameServiceSubsystem. Its destructor is at 0x16a9f0. The name is invented.
class UMatchmakingSubsystem : public USubsystem, public FExec {
public:
    virtual ~UMatchmakingSubsystem();
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
};

class UGameServiceSubsystem : public UMatchmakingSubsystem {
public:
    virtual ~UGameServiceSubsystem();

    class FGameServiceClient    *Client;
    INT                          unk_30;
    TArray<FGameServiceAccount>  Accounts;
    INT                          CurrentAccount;
    INT                          unk_44;
    TArray<FGameServiceMatch>    Matches;
    INT                          unk_54;
    FString                      unk_58;
    FString                      unk_64;
    FString                      unk_70;
    TArray<FGameServiceResult>   Results;
    BYTE                         unk_88[0x18];
};

// UGameServiceSubsystem::~UGameServiceSubsystem
UGameServiceSubsystem::~UGameServiceSubsystem()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_ServiceDestructor(UGameServiceSubsystem *Service)
{
    Service->UGameServiceSubsystem::~UGameServiceSubsystem();
}
