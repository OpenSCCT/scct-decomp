// campaign_leaf_498240.cpp -- constructor at VA 0x10d98240. It stores this object in the global
// at 0x1131a728 and allocates its 8-byte part (tagged "Platform.cpp", line 0x64), constructed
// from the table at 0x111ca738 and 0 (0x10d963a0). It then reads an 8-byte value: from the method
// at 0x10dab1a0 of the result of 0x10dab240 when the global at 0x1131a6b8 is null, else through
// 0x10d96260, and passes the value's method at 0x10d95f90 result to the method at 0x10dc7380 of
// the global object at 0x1131a730. The class and method names are invented.

#include "campaign_global_111ca738.h"
#include "campaign_global_1131a6b8.h"
#include "campaign_global_1131a728.h"
#include "campaign_global_1131a730.h"

void* operator new(unsigned int Size, const unsigned short* File, int Line);

class UnkType_10d98240_Part
{
public:
    UnkType_10d98240_Part(UnkType_111ca738* Table, int Value);

private:
    int unk_0;
    int unk_4;
};

struct UnkType_10d98240_Value
{
    int Unk_10d95f90();

    __int64 unk_0;
};

class UnkType_10d98240_Source
{
public:
    UnkType_10d98240_Source(const UnkType_10d98240_Source& Other);
    __int64 Unk_10dab1a0();

private:
    int unk_0;
    int unk_4;
};

UnkType_10d98240_Source Unk_10dab240();
void* Unk_10d96260(void* Value);

class UnkType_10d98240
{
public:
    UnkType_10d98240();

private:
    UnkType_10d98240_Part* unk_0;
};

// UnkType_10d98240::UnkType_10d98240
UnkType_10d98240::UnkType_10d98240()
{
    UnkType_10d98240_Value Value;

    GUnk_1131a728 = this;
    unk_0 = new(L"Platform.cpp", 0x64) UnkType_10d98240_Part(&GUnk_111ca738, 0);
    if ( GUnk_1131a6b8 == 0 )
    {
        Value.unk_0 = Unk_10dab240().Unk_10dab1a0();
    }
    else
    {
        Unk_10d96260(&Value);
    }
    GUnk_1131a730.Unk_10dc7380(Value.Unk_10d95f90());
}
