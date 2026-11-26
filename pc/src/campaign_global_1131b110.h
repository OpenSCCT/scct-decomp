// campaign_global_1131b110.h -- the global at VA 0x1131b110. A table whose method at 0x10961930
// finds the entry of a kind for an id; an entry keeps a pointer at 0xc. Name and type invented
// from its uses.
#ifndef CAMPAIGN_GLOBAL_1131B110_H
#define CAMPAIGN_GLOBAL_1131B110_H
struct UnkType_1131b110_Entry
{
    unsigned char unk_0[0xc];
    void* unk_c;
};

class UnkType_1131b110
{
public:
    UnkType_1131b110_Entry* Unk_10961930(int Kind, unsigned int Id);
};

extern UnkType_1131b110 GUnk_1131b110;
#endif
