// versus_callback_forwarder_2399e0.cpp -- a member that passes its stack arguments on to a stored callback

class UnkType_10b399e0
{
public:
    void UnkFunc_10b399e0(int Arg1, int Arg2, int Arg3);

private:
    unsigned char unk_00[0xcc];
    void (__stdcall *Callback)(int, int, int);
};

// UnkType_10b399e0::UnkFunc_10b399e0
void UnkType_10b399e0::UnkFunc_10b399e0(int Arg1, int Arg2, int Arg3)
{
    if (Callback != 0)
    {
        Callback(Arg1, Arg2, Arg3);
    }
}
