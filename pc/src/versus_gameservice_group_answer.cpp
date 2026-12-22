// versus_gameservice_group_answer.cpp -- the service's answer to a group of numbers
#include "versus_gameservice_match.h"

extern "C" {
__declspec(dllimport) int __cdecl sprintf(char *Dest, const char *Format, ...);
unsigned int __cdecl strlen(const char *Text);
int __cdecl strcmp(const char *A, const char *B);
}

extern ANSICHAR GServiceVersion[];      // 0x10c91240

enum { GROUP_Ladder = 1, GROUP_Empty = 4 };
enum { LOGON_Failed = 1, LOGON_OldVersion = 0x5e };     // NotifyLogonEvent's argument

// What a request of the type REQUEST_Group holds: the last five members of FGameServiceRequest.
struct FGroupRequest {
    INT  Id;
    INT  Kind;
    INT  unk_8;
    INT *Values;
    INT  Count;
};

// One number of a group.
struct FUbiGroupItem {
    INT unk_0;
    INT Value;
};

// TArray::Remove: a request can own the numbers it sent.
template<> void TArray<FGameServiceRequest>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FGameServiceRequest();
    FArray::Remove(Index, Count, sizeof(FGameServiceRequest));
}

// UnkFunc_10a70340: the callback SendGroup leaves with the service. The answer to the ladder group
// is the number of the session. The answer to the empty group is the version the service asks for;
// a program older than that is logged out.
void __stdcall UnkFunc_10a70340(UGameServiceSubsystem *Service, INT Id, INT Result,
                                const FUbiGroupItem *Items, INT Count)
{
    INT i;
    for (i = Service->Client->Requests.Num() - 1; i >= 0; i--)
        if (Service->Client->Requests(i).Type == REQUEST_Group
            && Service->Client->Requests(i).unk_8 == Id)
            break;
    if (i >= 0) {
        const FGroupRequest &Request = (FGroupRequest &)Service->Client->Requests(i).unk_8;
        if (Result >= 0) {
            if (Request.Kind == GROUP_Ladder) {
                if (Service->GameInfo && Service->unk_94 == Id) {
                    Service->GameInfo->sessionId = Items[0].Value;
                    Service->unk_94 = 0;
                }
            } else if (Request.Kind == GROUP_Empty) {
                ANSICHAR Version[0x20];
                sprintf(Version, "%d.%d", Items[0].Value, Items[1].Value);
                if (strcmp(Version,
                           GServiceVersion + strlen(GServiceVersion) - strlen(Version)) > 0) {
                    Service->Logout(0);
                    Service->NotifyLogonEvent(LOGON_OldVersion);
                } else
                    Service->NotifyLogonEvent(LOGON_Failed);
            }
        } else if (Request.Kind == GROUP_Empty)
            Service->NotifyLogonEvent(LOGON_Failed);
        Service->Client->Requests.Remove(i);
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (__stdcall *FGroupAnswer)(UGameServiceSubsystem *, INT, INT, const FUbiGroupItem *,
                                       INT);
FGroupAnswer Driver_GroupAnswer()
{
    return &UnkFunc_10a70340;
}
