// versus_event_text.cpp -- writes a ubi.com GameService event message to a text string,
// at file offset 0x261680 (VA 0x10b61680).
//
// The other names are invented; the texts, the 32-byte number buffer and the member offsets are
// the binary's.

#include "versus_diagnostic_text.h"
#include "versus_event_name.h"

// UnkType_10b614e0::Write
// Appends what Print writes to the console: the target name, the event name, the sender and
// every message byte.
void UnkType_10b614e0::Write(DiagnosticText& Text)
{
    char Name[128];
    unsigned int i;

    CopyTargetName(unk_0d, Name);
    Text << Name << ":";
    CopyEventName(Name);
    Text << Name << ":   ";
    Text << "  Sender=" << unk_18;
    Text << "  Message=";
    for (i = 0; i < unk_14; i++) {
        Text << unk_10[i] << "-";
    }
    Text << "\n";
}
