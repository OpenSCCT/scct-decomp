// versus_event_name.cpp -- names and console dump of a ubi.com GameService event message,
// at file offsets 0x261430, 0x2614e0 and 0x2615e0 (VA 0x10b61430, 0x10b614e0, 0x10b615e0).
//
// The names are the strings the functions print; the numbers are the cases of their
// switches, in the order of the retail arms. The class and method names are invented; the
// member offsets and widths are the binary's.
#include "versus_build.h"
#include "versus_event_name.h"
#include <stdio.h>

// UnkType_10b614e0::CopyTargetName
// Prints the name of a known send target; an unknown one is written as its number.
void UnkType_10b614e0::CopyTargetName(unsigned char Target, char *Buffer)
{
    switch (Target) {
    case 5:
        sprintf(Buffer, "SENDTOALLPLAYERS");
        break;
    case 1:
        sprintf(Buffer, "SENDTOOTHERPLAYERS");
        break;
    case 2:
        sprintf(Buffer, "SENDTOPLAYERGROUP");
        break;
    case 3:
        sprintf(Buffer, "SENDTOPLAYER");
        break;
    case 4:
        sprintf(Buffer, "SENDTOSERVER");
        break;
    default:
        sprintf(Buffer, "%d", Target);
    }
}

// UnkType_10b614e0::CopyEventName
// Prints the name of a known event; an unknown event is written as its number.
void UnkType_10b614e0::CopyEventName(char *Buffer)
{
    switch (*unk_10) {
    case 250:
        sprintf(Buffer, "EVENT_REGISTER");
        break;
    case 249:
        sprintf(Buffer, "EVENT_OWNID");
        break;
    case 243:
        sprintf(Buffer, "EVENT_NEWPLAYER");
        break;
    case 242:
        sprintf(Buffer, "EVENT_PLAYERLEFT");
        break;
    case 241:
        sprintf(Buffer, "EVENT_NEWMASTER");
        break;
    case 240:
        sprintf(Buffer, "EVENT_SERVERTIME");
        break;
    case 239:
        sprintf(Buffer, "EVENT_PLAYERINFOS");
        break;
    default:
        sprintf(Buffer, "%d", *unk_10);
    }
}

// UnkType_10b614e0::Print
// Writes the target name, the event name, the sender and every message byte to the console.
void UnkType_10b614e0::Print()
{
    char Name[128];
    unsigned int i;

    CopyTargetName(unk_0d, Name);
    printf("%s:", Name);
    CopyEventName(Name);
    printf("%s:   ", Name);
    printf("  Sender=%d", unk_18);
    printf("  Message=");
    for (i = 0; i < unk_14; i++) {
        printf("%d-", unk_10[i]);
    }
    printf("\n");
}
