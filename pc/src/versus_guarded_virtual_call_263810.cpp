// versus_guarded_virtual_call_263810.cpp -- a null-checked call to a virtual of the first argument

class UnkType_10b63810
{
public:
    virtual void VirtualSlot0();
    virtual bool VirtualSlot1(int Arg1, int Arg2, int Arg3, int Arg4);
};

// UnkFunc_10b63810
bool __stdcall UnkFunc_10b63810(UnkType_10b63810 *Object, int Arg1, int Arg2, int Arg3, int Arg4)
{
    if (Object == 0)
    {
        return false;
    }
    return Object->VirtualSlot1(Arg1, Arg2, Arg3, Arg4);
}
