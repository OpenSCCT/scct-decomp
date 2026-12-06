// versus_stdcall_virtual_thunk_276fa0.cpp -- a function that tail-calls a __stdcall virtual of its argument

class UnkType_10b76fa0
{
public:
    virtual long __stdcall VirtualSlot0() = 0;
    virtual long __stdcall VirtualSlot1() = 0;
    virtual long __stdcall VirtualSlot2() = 0;
    virtual long __stdcall VirtualSlot3() = 0;
    virtual long __stdcall VirtualSlot4() = 0;
    virtual long __stdcall VirtualSlot5() = 0;
    virtual long __stdcall VirtualSlot6() = 0;
};

// UnkFunc_10b76fa0
long __stdcall UnkFunc_10b76fa0(UnkType_10b76fa0 *Object)
{
    return Object->VirtualSlot6();
}
