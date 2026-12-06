// versus_callback_forwarder_2399d0.cpp -- a member that passes its stack arguments on to a stored callback

class UnkType_10b399d0
{
public:
    void UnkFunc_10b399d0(int Arg1, int Arg2, int Arg3, int Arg4);

private:
    unsigned char unk_00[0xc8];
    void (__stdcall *Callback)(int, int, int, int);
};

// UnkType_10b399d0::UnkFunc_10b399d0
void UnkType_10b399d0::UnkFunc_10b399d0(int Arg1, int Arg2, int Arg3, int Arg4)
{
    if (Callback != 0)
    {
        Callback(Arg1, Arg2, Arg3, Arg4);
    }
}
