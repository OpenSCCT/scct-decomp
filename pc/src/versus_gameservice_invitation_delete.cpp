// versus_gameservice_invitation_delete.cpp -- UGameServiceSubsystem::CurrentInvitationDelete
#include "versus_gameservice.h"

// Removes elements, destroying each one first. An invitation has nothing to destroy.
template<> inline void TArray<FGameServiceInvite>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (*this)(i).~FGameServiceInvite();
    FArray::Remove(Index, Count, sizeof(FGameServiceInvite));
}

// UGameServiceSubsystem::CurrentInvitationDelete: forgets the invitation in hand.
void UGameServiceSubsystem::CurrentInvitationDelete()
{
    if (Client->unk_500 < Client->Invites.Num())
        Client->Invites.Remove(Client->unk_500);
    Client->unk_500 = -1;
    Client->unk_4fc = -1;
    Client->unk_4f8 = -1;
    Client->unk_4f4 = -1;
}
