// versus_guarded_virtual_call_263600.cpp -- a null-checked call to a virtual of the first argument

class UnkType_10b63600
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual bool VirtualSlot3(int Arg1, int Arg2, int Arg3, int Arg4);
};

// UnkFunc_10b63600
bool __stdcall UnkFunc_10b63600(UnkType_10b63600 *Object, int Arg1, int Arg2, int Arg3, int Arg4)
{
    if (Object == 0)
    {
        return false;
    }
    return Object->VirtualSlot3(Arg1, Arg2, Arg3, Arg4);
}
