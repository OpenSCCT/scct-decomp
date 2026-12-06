// versus_callback_forwarder_239a00.cpp -- a member that passes its stack arguments on to a stored callback

class UnkType_10b39a00
{
public:
    void UnkFunc_10b39a00(int Arg1, int Arg2);

private:
    unsigned char unk_00[0xd4];
    void (__stdcall *Callback)(int, int);
};

// UnkType_10b39a00::UnkFunc_10b39a00
void UnkType_10b39a00::UnkFunc_10b39a00(int Arg1, int Arg2)
{
    if (Callback != 0)
    {
        Callback(Arg1, Arg2);
    }
}
