// sndmanager_methods.h -- the methods of the sound manager that the forwarding functions reach. The
// function at VA 0x11056900 returns the address of the global at VA 0x1132ea08. guess: the object is
// the SndManager of the sibling builds. The class and method names are invented.
#ifndef CAMPAIGN_LIB_DARE_SNDMANAGER_METHODS_H
#define CAMPAIGN_LIB_DARE_SNDMANAGER_METHODS_H

class UnkType_11056900
{
public:
    void Unk_11056950(int First, int Second);
    void Unk_11056d70(int Value);
    void Unk_11056db0(int Value);
    void Unk_11057270();
    void Unk_110572b0(int Value);
    void Unk_11057640(int Value);
    void Unk_11057680(int Value);
    void Unk_11057790(int Value);
    void Unk_11057830(int Value);
    void Unk_11057870(int Value);
    void Unk_110579d0(int Value);
    void Unk_11057b20(int Value);
    void Unk_11057b30(int Value);
    void Unk_11058600(int First, int Second, int Third, int Fourth, int Fifth);
    void Unk_110587a0(int Value);
    void Unk_11058830(int Value);
    void Unk_11058960(int First, int Second, int Third, int Fourth);
    void Unk_11059330(int First, int Second, int Third, int Fourth, int Fifth);
    int Unk_11059980(int Value, int Mode);
    void Unk_11059d50(int Value);
    int Unk_11059dd0(int Value);
    int Unk_11059e50(int Value, int Arg);
    void Unk_1105a5f0(int First, int Second);
    void Unk_1105a610(int Value);
    void Unk_1105a6b0(const int& First, int Second, int Third, int Fourth);
};

UnkType_11056900* Unk_11056900();

#endif
