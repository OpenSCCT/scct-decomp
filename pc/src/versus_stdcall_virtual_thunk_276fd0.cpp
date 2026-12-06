// versus_stdcall_virtual_thunk_276fd0.cpp -- a function that tail-calls a __stdcall virtual of its argument

class UnkType_10b76fd0
{
public:
    virtual long __stdcall VirtualSlot0() = 0;
    virtual long __stdcall VirtualSlot1() = 0;
    virtual long __stdcall VirtualSlot2() = 0;
    virtual long __stdcall VirtualSlot3() = 0;
    virtual long __stdcall VirtualSlot4() = 0;
    virtual long __stdcall VirtualSlot5() = 0;
    virtual long __stdcall VirtualSlot6() = 0;
    virtual long __stdcall VirtualSlot7() = 0;
    virtual long __stdcall VirtualSlot8() = 0;
    virtual long __stdcall VirtualSlot9() = 0;
    virtual long __stdcall VirtualSlot10() = 0;
};

// UnkFunc_10b76fd0
long __stdcall UnkFunc_10b76fd0(UnkType_10b76fd0 *Object)
{
    return Object->VirtualSlot10();
}
