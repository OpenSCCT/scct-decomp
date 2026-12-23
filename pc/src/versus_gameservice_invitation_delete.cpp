// versus_gameservice_invitation_delete.cpp -- UGameServiceSubsystem::CurrentInvitationDelete
#include "versus_gameservice.h"

// Removes elements, destroying each one first. An invitation has nothing to destroy.
template<> inline void TArray<FUbiInvite>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (*this)(i).~FUbiInvite();
    FArray::Remove(Index, Count, sizeof(FUbiInvite));
}

// UGameServiceSubsystem::CurrentInvitationDelete: forgets the invitation in hand.
void UGameServiceSubsystem::CurrentInvitationDelete()
{
    if (Client->Stats.Invite < Client->Invites.Num())
        Client->Invites.Remove(Client->Stats.Invite);
    Client->Stats.Invite = -1;
    Client->Stats.unk_38[2] = -1;
    Client->Stats.unk_38[1] = -1;
    Client->Stats.unk_38[0] = -1;
}
