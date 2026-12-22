// versus_level_welcome_player.cpp -- what a server sends to a player it lets in
#include "versus_level_received_text.h"

const TCHAR *GetLocalizedPackageName(FName PackageName);    // 0x20080

// ULevel::WelcomePlayer: the packages both ends need, then the level and whether the player is
// alone in it.
void ULevel::WelcomePlayer(UNetConnection *Connection, const TCHAR *Optional)
{
    Connection->PackageMap->Copy(*Connection->Driver->MasterMap);
    Connection->SendPackageMap();
    if (*Optional)
        Connection->Logf(L"WELCOME LEVEL=%s LONE=%i %s", GetLocalizedPackageName(GetOuter()->GetFName()),
                         GetLevelInfo()->bLonePlayer, Optional);
    else
        Connection->Logf(L"WELCOME LEVEL=%s LONE=%i", GetLocalizedPackageName(GetOuter()->GetFName()),
                         GetLevelInfo()->bLonePlayer);
    Connection->FlushNet();
}

// Scaffolding for the link, not part of the unit.
extern const TCHAR GReason[];
void Driver_f78e0(ULevel *A, UNetConnection *B, ULevel *C, UNetConnection *D)
{
    A->WelcomePlayer(B);
    C->WelcomePlayer(D, GReason);
}
