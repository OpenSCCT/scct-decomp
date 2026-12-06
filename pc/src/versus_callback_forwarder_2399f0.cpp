// versus_callback_forwarder_2399f0.cpp -- a member that passes its stack arguments on to a stored callback

class UnkType_10b399f0
{
public:
    void UnkFunc_10b399f0(int Arg1, int Arg2, int Arg3, int Arg4, int Arg5);

private:
    unsigned char unk_00[0xd0];
    void (__stdcall *Callback)(int, int, int, int, int);
};

// UnkType_10b399f0::UnkFunc_10b399f0
void UnkType_10b399f0::UnkFunc_10b399f0(int Arg1, int Arg2, int Arg3, int Arg4, int Arg5)
{
    if (Callback != 0)
    {
        Callback(Arg1, Arg2, Arg3, Arg4, Arg5);
    }
}
