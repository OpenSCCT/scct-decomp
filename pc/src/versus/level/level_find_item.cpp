// level_find_item.cpp -- ULevel::GetActorIndex
//
// Linear search of an INT array held at +0x2c (Data) / +0x30 (Num) of an unidentified owner object;
// returns the index of Value or INDEX_NONE (-1).

typedef int INT;

class ULevel
{
public:
    char unk_0[0x2c];
    INT *Data;
    INT  Num;

    INT GetActorIndex(INT Value);
};

__declspec(noinline) INT ULevel::GetActorIndex(INT Value)
{
    for (INT i = 0; i < Num; i++)
        if (Data[i] == Value)
            return i;
    return -1;
}

// Scaffolding for the link, not part of the units.
INT Driver_118000(ULevel *Obj, INT Value)
{
    return Obj->GetActorIndex(Value);
}
