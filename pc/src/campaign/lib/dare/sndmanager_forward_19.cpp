// sndmanager_forward_19.cpp -- free function at VA 0x1104fcd0: calls the method at VA 0x11056950
// with its two arguments on the object returned by VA 0x11056900. All names are invented.

class UnkType_11056900
{
public:
    void Unk_11056950(int First, int Second);
    void Unk_11056d70(int Value);
    void Unk_11056db0(int Value);
    void Unk_11057270();
    void Unk_11057640(int Value);
    void Unk_11057680(int Value);
    void Unk_11057790(int Value);
    void Unk_11057830(int Value);
    void Unk_11057870(int Value);
    void Unk_110579d0(int Value);
    void Unk_11057b20(int Value);
    void Unk_11057b30(int Value);
    void Unk_110587a0(int Value);
    void Unk_11058830(int Value);
    void Unk_1105a5f0(int First, int Second);
    void Unk_1105a610(int Value);
};

UnkType_11056900* Unk_11056900();

// Unk_1104fcd0
void Unk_1104fcd0(int First, int Second)
{
    Unk_11056900()->Unk_11056950(First, Second);
}
