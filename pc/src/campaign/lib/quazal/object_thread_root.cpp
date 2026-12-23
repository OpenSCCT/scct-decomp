// object_thread_root.cpp -- functions at file offsets 0x4bfaf0 to 0x4bffd0.

// File offset 0x4bfaf0, VA 0x10dbfaf0: it stores Priority at offset 0x10 and passes it to
// SetThreadPriority with the thread handle the object at offset 8 holds. The class, method and
// member names are invented; the offset and the bytes are the binary's.

extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* Thread, int Priority);

struct UnkType_10dbfaf0_Thread
{
    void* unk_0;
};

class UnkType_10dbfaf0
{
public:
    int unk_0;
    int unk_4;
    UnkType_10dbfaf0_Thread* unk_8;
    int unk_c;
    int unk_10;

    void Unk_10dbfaf0(int Priority);
};

// UnkType_10dbfaf0::Unk_10dbfaf0
void UnkType_10dbfaf0::Unk_10dbfaf0(int Priority)
{
    unk_10 = Priority;
    SetThreadPriority(unk_8->unk_0, Priority);
}

// File offset 0x4bffd0, VA 0x10dbffd0: the virtual destructor frees the block at offset 8, if any,
// with the function at 0x10d87b90 and then destroys the member at offset 4 with the destructor at
// 0x10d7cf40. The class, function and member names are invented; the offset and the bytes are the
// binary's.

void Unk_10d87b90(void* Block);

class UnkType_10dbffd0_Member
{
public:
    int unk_0;

    ~UnkType_10dbffd0_Member();
};

class UnkType_10dbffd0
{
public:
    UnkType_10dbffd0_Member unk_4;
    void* unk_8;

    virtual ~UnkType_10dbffd0();
};

// UnkType_10dbffd0::~UnkType_10dbffd0
UnkType_10dbffd0::~UnkType_10dbffd0()
{
    if ( unk_8 != 0 )
    {
        Unk_10d87b90(unk_8);
    }
}
