// campaign_global_1131b198.h -- the global at VA 0x1131b198. A pointer to an 8-byte table created
// on first use, whose method at 0x10db3c90 finds the entry of a class id. Names and types
// invented from its uses.
#ifndef CAMPAIGN_GLOBAL_1131B198_H
#define CAMPAIGN_GLOBAL_1131B198_H
class UnkType_1131b198_Entry;

class UnkType_1131b198
{
public:
    UnkType_1131b198();
    ~UnkType_1131b198();
    UnkType_1131b198_Entry* Unk_10db3c90(unsigned int ClassId);

private:
    int unk_0;
    int unk_4;
};

extern UnkType_1131b198* GUnk_1131b198;
#endif
