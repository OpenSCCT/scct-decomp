// ubi_client_name_banned.cpp -- the ubi.com client's list of names it refuses
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../core/app_from_ansi.h"
#include "../ubi/array_inlines.h"
#include "gameservice_subsystem.h"

#define BANNED_NAME_LENGTH 0x10

// FUbiClient::OnIgnoreFriend
void FUbiClient::OnIgnoreFriend(const ANSICHAR *Name)
{
    INT Index = -1;
    for (INT i = 0; i < BannedNames.Num(); i++) {
        if (appStricmp(appAnsiToText(Name, 0), BannedNames(i).Name) == 0) {
            Index = i;
            break;
        }
    }
    if (Index == -1) {
        // FAKEMATCH: the original is most likely BannedNames.AddZeroed(). That form stays a call
        // here, where retail has the two steps inline.
        FArray *Names = &BannedNames;
        INT New = Names->FArray::Add(1, sizeof(FUbiBannedName));
        ZeroItems(*Names, New, 1, sizeof(FUbiBannedName));
        Index = New;
    }
    appStrncpy(BannedNames(Index).Name, appAnsiToText(Name, 0), BANNED_NAME_LENGTH);
    bListChanged[UBILIST_BlackList] = 1;
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
FMalloc **Driver_MallocAddress()
{
    return &GMalloc;
}
