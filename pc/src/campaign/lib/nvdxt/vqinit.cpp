// vqinit.cpp -- functions at file offsets 0x6582d0 to 0x658570.

// Thiscall method at VA 0x10f582d0 taking two values and a buffer: allocates a 12-byte record with
// the cdecl function at VA 0x10901480, stores the two values in it, allocates twice the count at
// 0x148 bytes, copies that many bytes of the buffer into it, stores it at 0x08 of the record,
// increments the counter at 0x160 and returns the record. The class, method and member names are
// invented; the offsets and addresses are the binary's.

extern "C" void* __cdecl memcpy(void* Dest, const void* Source, unsigned int Count);
#pragma intrinsic(memcpy)

void* __cdecl Unk_10901480(unsigned int Size);

struct UnkType_10f582d0_Record
{
    int unk_0;
    int unk_4;
    void* unk_8;
};

class UnkType_10f582d0
{
public:
    UnkType_10f582d0_Record* Unk_10f582d0(int First, int Second, const void* Data);

private:
    unsigned char unk_000[0x148];
    int unk_148;
    unsigned char unk_14c[0x160 - 0x14c];
    int unk_160;
};

// UnkType_10f582d0::Unk_10f582d0
UnkType_10f582d0_Record* UnkType_10f582d0::Unk_10f582d0(int First, int Second, const void* Data)
{
    UnkType_10f582d0_Record* Record;

    Record = (UnkType_10f582d0_Record*)Unk_10901480(sizeof(UnkType_10f582d0_Record));
    Record->unk_0 = First;
    Record->unk_4 = Second;
    Record->unk_8 = Unk_10901480(unk_148 * sizeof(unsigned short));
    memcpy(Record->unk_8, Data, unk_148 * sizeof(unsigned short));
    unk_160++;
    return Record;
}

// Thiscall method at VA 0x10f58570 taking a list and three values: takes the list's count at 0x04
// as an index and increments it, stores the result of the method at VA 0x10f582d0 (given the three
// values) at that index of the array at 0x10, then calls the method at VA 0x10f585d0 with the list
// when the index was zero, or the method at VA 0x10f58660 with the list's values at 0x08 and 0x0c
// and the third value otherwise. The class, method and member names are invented; the offsets and
// addresses are the binary's.

struct UnkType_10f58570_List
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int* unk_10;
};

class UnkType_10f58570
{
public:
    void Unk_10f58570(UnkType_10f58570_List* List, int First, int Second, int Third);
    int Unk_10f582d0(int First, int Second, int Third);
    void Unk_10f585d0(UnkType_10f58570_List* List);
    void Unk_10f58660(int First, int Second, int Third);
};

// UnkType_10f58570::Unk_10f58570
void UnkType_10f58570::Unk_10f58570(UnkType_10f58570_List* List, int First, int Second, int Third)
{
    int Index = List->unk_04++;

    List->unk_10[Index] = Unk_10f582d0(First, Second, Third);
    if ( Index == 0 )
    {
        Unk_10f585d0(List);
    }
    else
    {
        Unk_10f58660(List->unk_08, List->unk_0c, Third);
    }
}
