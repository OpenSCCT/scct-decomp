// event_name.h -- a ubi.com GameService event message, as its naming and dump
// functions use it
//
// The class and method names are invented; the member offsets and widths are the binary's.
#ifndef CAMPAIGN_UBI_EVENT_NAME_H
#define CAMPAIGN_UBI_EVENT_NAME_H

class DiagnosticText;

class UnkType_10b614e0
{
public:
    void CopyTargetName(unsigned char Target, char *Buffer);
    void CopyEventName(char *Buffer);
    void Print();
    void Write(DiagnosticText &Text);

    unsigned char unk_00[0xd];
    unsigned char unk_0d;               // selects the name CopyTargetName prints
    unsigned char unk_0e[0x2];
    unsigned char *unk_10;              // message bytes; the first is the event number
    unsigned int unk_14;                // number of message bytes
    short unk_18;                       // printed as the sender
};

#endif // CAMPAIGN_UBI_EVENT_NAME_H
