// versus_guarded_virtual_call_263630.cpp -- a null-checked call to a virtual of the first argument

class UnkType_10b63630
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual bool VirtualSlot4(int Arg1, int Arg2, int Arg3, int Arg4);
};

// UnkFunc_10b63630
bool __stdcall UnkFunc_10b63630(UnkType_10b63630 *Object, int Arg1, int Arg2, int Arg3, int Arg4)
{
    if (Object == 0)
    {
        return false;
    }
    return Object->VirtualSlot4(Arg1, Arg2, Arg3, Arg4);
}
