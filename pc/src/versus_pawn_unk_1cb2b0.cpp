// versus_pawn_unk_1cb2b0.cpp -- the pawn's per-step state copy at RVA 0x1cb2b0

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;
};

// The virtual functions below the one this unit calls are not identified.
class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();

    void eventUnnamed_157(FLOAT Arg);
};

// guess: the receiver is a pawn; its class and the split of these members are not recovered.
class APawn : public UObject {
public:
    virtual void VirtualSlot83(FLOAT DeltaSeconds);

    BYTE     unk_4[0x94];
    FVector  unk_98;
    BYTE     unk_a4[0x40];
    INT      unk_e4;
    BYTE     unk_e8[0xd4];
    UObject *unk_1bc;
    BYTE     unk_1c0[0x118];
    BYTE     unk_2d8;
    BYTE     unk_2d9[0x17];
    DWORD    unk_2f0;
    BYTE     unk_2f4[0x58];
    FVector  unk_34c;
    BYTE     unk_358[0x120];
    FLOAT    unk_478;
    BYTE     unk_47c[0x2a];
    BYTE     unk_4a6;
    BYTE     unk_4a7;
    DWORD    unk_4a8;
    BYTE     unk_4ac[0x2];
    BYTE     unk_4ae;

    void sub_1cb2b0(FLOAT DeltaSeconds);
};

// APawn::sub_1cb2b0
void APawn::sub_1cb2b0(FLOAT DeltaSeconds)
{
    if (!(unk_2f0 & 0x20000000) && (unk_4ae & 1) && unk_1bc) {
        VirtualSlot83(DeltaSeconds);
    }
    unk_4a6 = unk_2d8;
    unk_478 = (FLOAT)unk_e4;
    unk_34c = unk_98;
    if (unk_4a8 & 0x100000) {
        eventUnnamed_157(DeltaSeconds);
    }
}
