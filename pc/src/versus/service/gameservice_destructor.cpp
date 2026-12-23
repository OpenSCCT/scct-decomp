// gameservice_destructor.cpp -- UGameServiceSubsystem::~UGameServiceSubsystem
//
// The three arrays are ordinary TArray members. The link gives their destructors a convention of
// its own, with the array on the stack. Member names follow service/gameservice.h; an unk_ member
// is known by its offset only. Of the element types only the size and the destructor matter here.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"

struct FGameServiceAccount {
    FString Name;
    FString Password;
    _WORD   Flags;
};
struct FGameServiceMatch { BYTE unk_0[0x414]; };
struct FGameServiceResult { BYTE unk_0[0x44]; };

#include "matchmaking_subsystem.h"
#include "../object/object_destroy.h"

class UGameServiceSubsystem : public UMatchmakingSubsystem {
public:
    virtual ~UGameServiceSubsystem();

    class FGameServiceClient    *Client;
    TArray<FGameServiceAccount>  Accounts;
    INT                          CurrentAccount;
    INT                          ConnectResult;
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
