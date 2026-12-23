// online_manager_calls.cpp -- free functions that pass their arguments to one method of the online manager,
// the object the global at VA 0x111fa6dc points to, or hand out one of its texts. The class name OnlineManager,
// the method, member and function names are invented; the offsets are the binary's.

// Four of its texts are read here. Only their offsets are known, not their lengths.
class OnlineManager
{
public:
    unsigned char Unk_10b05900();
    unsigned char Unk_10b05c70();
    void Unk_10b05ea0(int, int);
    unsigned char Unk_10b090f0(int);
    void Unk_10b06080(int);
    void Unk_10b060b0(int);
    void Unk_10b060e0(int);
    void Unk_10b06110(int);
    unsigned char Unk_10b07ef0(int);
    unsigned char Unk_10b06140();
    unsigned char Unk_10b07f30();
    unsigned char Unk_10b061f0();
    void Unk_10b07f70(int, int);
    void Unk_10b08f60(int, int);
    void Unk_10b06210(int, int);
    void Unk_10b06230(int, int);
    void Unk_10b06250(int, int);
    void Unk_10b074a0(int);
    unsigned char Unk_10b063e0();
    unsigned char Unk_10b06410();
    void Unk_10b06270(int, int);
    void Unk_10b065b0(int);
    unsigned char Unk_10b089d0();
    unsigned char Unk_10b066a0(int);
    unsigned char Unk_10b066f0(int);
    unsigned char Unk_10b06740(int);
    unsigned char Unk_10b06780(int);
    void Unk_10b06820(int, int);
    void Unk_10b06840(int, int);
    void Unk_10b06860(int, int);
    void Unk_10b068a0(int, int);
    void Unk_10b068c0(int, int);
    void Unk_10b068e0(int, int);
    unsigned char Unk_10b0b860();
    void Unk_10b0a010(int);
    unsigned char Unk_10b09fd0();
    unsigned char Unk_10b0b990(int);
    void Unk_10b09ff0(int, int);
    unsigned char Unk_10b0a9a0(int);
    void Unk_10b06c20(int);
    void Unk_10b06e00(int);
    unsigned char Unk_10b06f00(int);

    char unk_0000[0x1681];
    char unk_1681[0x2406 - 0x1681];
    char unk_2406[0x2416 - 0x2406];
    char unk_2416[0x2427 - 0x2416];
    char unk_2427[1];
};

extern OnlineManager* GUnk_111fa6dc;

int Unk_10cccd30(char* Text);
// Unk_10aa3f90
bool Unk_10aa3f90()
{
    return GUnk_111fa6dc->Unk_10b05900();
}

// Unk_10aa4020
bool Unk_10aa4020()
{
    if ( GUnk_111fa6dc )
    {
        return GUnk_111fa6dc->Unk_10b05c70();
    }
    return true;
}

// Unk_10aa40b0
void Unk_10aa40b0(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b05ea0(Arg0, Arg1);
}

// Unk_10aa40d0
bool Unk_10aa40d0(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b090f0(Arg0);
}

// Unk_10aa4240
void Unk_10aa4240(int Arg0)
{
    GUnk_111fa6dc->Unk_10b06080(Arg0);
}

// Unk_10aa4260
void Unk_10aa4260(int Arg0)
{
    GUnk_111fa6dc->Unk_10b060b0(Arg0);
}

// Unk_10aa4280
void Unk_10aa4280(int Arg0)
{
    GUnk_111fa6dc->Unk_10b060e0(Arg0);
}

// Unk_10aa42a0
int Unk_10aa42a0()
{
    return Unk_10cccd30(GUnk_111fa6dc->unk_2406);
}

// Unk_10aa42c0
int Unk_10aa42c0()
{
    return Unk_10cccd30(GUnk_111fa6dc->unk_2416);
}

// Unk_10aa42e0
int Unk_10aa42e0()
{
    return Unk_10cccd30(GUnk_111fa6dc->unk_2427);
}

// Unk_10aa4300
void Unk_10aa4300(int Arg0)
{
    GUnk_111fa6dc->Unk_10b06110(Arg0);
}

// Unk_10aa4380
bool Unk_10aa4380(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b07ef0(Arg0);
}

// Unk_10aa43a0
bool Unk_10aa43a0()
{
    return GUnk_111fa6dc->Unk_10b06140();
}

// Unk_10aa43f0
bool Unk_10aa43f0()
{
    return GUnk_111fa6dc->Unk_10b07f30();
}

// Unk_10aa4410
bool Unk_10aa4410()
{
    return GUnk_111fa6dc->Unk_10b061f0();
}

// Unk_10aa4430
void Unk_10aa4430(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b07f70(Arg0, Arg1);
}

// Unk_10aa4450
void Unk_10aa4450(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b08f60(Arg0, Arg1);
}

// Unk_10aa4470
void Unk_10aa4470(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b06210(Arg0, Arg1);
}

// Unk_10aa44b0
void Unk_10aa44b0(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b06230(Arg0, Arg1);
}

// Unk_10aa44d0
void Unk_10aa44d0(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b06250(Arg0, Arg1);
}

// Unk_10aa4580
void Unk_10aa4580(int Arg0)
{
    GUnk_111fa6dc->Unk_10b074a0(Arg0);
}

// Unk_10aa45a0
bool Unk_10aa45a0()
{
    return GUnk_111fa6dc->Unk_10b063e0();
}

// Unk_10aa45c0
bool Unk_10aa45c0()
{
    return GUnk_111fa6dc->Unk_10b06410();
}

// Unk_10aa45e0
void Unk_10aa45e0(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b06270(Arg0, Arg1);
}

// Unk_10aa4600
void Unk_10aa4600(int Arg0)
{
    GUnk_111fa6dc->Unk_10b065b0(Arg0);
}

// Unk_10aa4660
bool Unk_10aa4660()
{
    return GUnk_111fa6dc->Unk_10b089d0();
}

// Unk_10aa4680
bool Unk_10aa4680(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b066a0(Arg0);
}

// Unk_10aa46a0
bool Unk_10aa46a0(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b066f0(Arg0);
}

// Unk_10aa46c0
bool Unk_10aa46c0(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b06740(Arg0);
}

// Unk_10aa46e0
bool Unk_10aa46e0(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b06780(Arg0);
}

// Unk_10aa4740
void Unk_10aa4740(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b06820(Arg0, Arg1);
}

// Unk_10aa4760
void Unk_10aa4760(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b06840(Arg0, Arg1);
}

// Unk_10aa4780
void Unk_10aa4780(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b06860(Arg0, Arg1);
}

// Unk_10aa47c0
void Unk_10aa47c0(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b068a0(Arg0, Arg1);
}

// Unk_10aa47e0
void Unk_10aa47e0(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b068c0(Arg0, Arg1);
}

// Unk_10aa4800
void Unk_10aa4800(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b068e0(Arg0, Arg1);
}

// Unk_10aa4860
bool Unk_10aa4860()
{
    return GUnk_111fa6dc->Unk_10b0b860();
}

// Unk_10aa4880
void Unk_10aa4880(int Arg0)
{
    GUnk_111fa6dc->Unk_10b0a010(Arg0);
}

// Unk_10aa48a0
int Unk_10aa48a0()
{
    return Unk_10cccd30(GUnk_111fa6dc->unk_1681);
}

// Unk_10aa48c0
bool Unk_10aa48c0()
{
    return GUnk_111fa6dc->Unk_10b09fd0();
}

// Unk_10aa48e0
bool Unk_10aa48e0(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b0b990(Arg0);
}

// Unk_10aa4900
void Unk_10aa4900(int Arg0, int Arg1)
{
    GUnk_111fa6dc->Unk_10b09ff0(Arg0, Arg1);
}

// Unk_10aa4930
bool Unk_10aa4930(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b0a9a0(Arg0);
}

// Unk_10aa49b0
void Unk_10aa49b0(int Arg0)
{
    GUnk_111fa6dc->Unk_10b06c20(Arg0);
}

// Unk_10aa49d0
void Unk_10aa49d0(int Arg0)
{
    GUnk_111fa6dc->Unk_10b06e00(Arg0);
}

// Unk_10aa4a10
bool Unk_10aa4a10(int Arg0)
{
    return GUnk_111fa6dc->Unk_10b06f00(Arg0);
}
