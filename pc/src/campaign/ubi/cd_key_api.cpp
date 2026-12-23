// cd_key_api.cpp -- functions at file offsets 0x627f20 to 0x628320.

#include "ubi_globals.h"

// Thiscall method at VA 0x10f27f20: returns the result of the method at VA 0x10f28180 when its
// argument is zero, otherwise that of the method at VA 0x10f28140 given the argument. The class and
// method names are invented.

class UnkType_10f27f20
{
public:
    int Unk_10f28180();
    int Unk_10f28140(int Value);
    int Unk_10f27f20(int Value);
};

// UnkType_10f27f20::Unk_10f27f20
int UnkType_10f27f20::Unk_10f27f20(int Value)
{
    if ( !Value )
    {
        return Unk_10f28180();
    }
    return Unk_10f28140(Value);
}

// Free function at VA 0x10f28180: when the global at VA 0x11321c90 is set, deletes the object it
// points to through its virtual destructor and clears the global. All names are invented.

// Unk_10f28180
void Unk_10f28180()
{
    if ( GUnk_11321c90 )
    {
        delete GUnk_11321c90;
        GUnk_11321c90 = 0;
    }
}

// Stdcall function at VA 0x10f281c0: when the object is not null, returns the result of the method
// at VA 0x10f290b0 on it given the second argument; otherwise false. All names are invented.

class UnkType_10f290b0
{
public:
    bool Unk_10f290b0(int Value);
};

// Unk_10f281c0
bool __stdcall Unk_10f281c0(UnkType_10f290b0* Object, int Value)
{
    if ( Object )
    {
        return Object->Unk_10f290b0(Value);
    }
    return false;
}

// Stdcall function at VA 0x10f282c0: when the object is not null, passes the second argument to the
// method at VA 0x10f2be70 on it and returns true; otherwise false. All names are invented.

class UnkType_10f2be70
{
public:
    void Unk_10f2be70(int Value);
};

// Unk_10f282c0
bool __stdcall Unk_10f282c0(UnkType_10f2be70* Object, int Value)
{
    if ( Object )
    {
        Object->Unk_10f2be70(Value);
        return true;
    }
    return false;
}

// Stdcall function at VA 0x10f282e0: when the object is not null, passes the second argument to the
// method at VA 0x10f2be80 on it and returns true; otherwise false. All names are invented.

class UnkType_10f2be80
{
public:
    void Unk_10f2be80(int Value);
};

// Unk_10f282e0
bool __stdcall Unk_10f282e0(UnkType_10f2be80* Object, int Value)
{
    if ( Object )
    {
        Object->Unk_10f2be80(Value);
        return true;
    }
    return false;
}

// Stdcall function at VA 0x10f28300: when the object is not null, passes the second argument to the
// method at VA 0x10f2be90 on it and returns true; otherwise false. All names are invented.

class UnkType_10f2be90
{
public:
    void Unk_10f2be90(int Value);
};

// Unk_10f28300
bool __stdcall Unk_10f28300(UnkType_10f2be90* Object, int Value)
{
    if ( Object )
    {
        Object->Unk_10f2be90(Value);
        return true;
    }
    return false;
}

// Stdcall function at VA 0x10f28320: when the object is not null, passes the second argument to the
// method at VA 0x10f2bea0 on it and returns true; otherwise false. All names are invented.

class UnkType_10f2bea0
{
public:
    void Unk_10f2bea0(int Value);
};

// Unk_10f28320
bool __stdcall Unk_10f28320(UnkType_10f2bea0* Object, int Value)
{
    if ( Object )
    {
        Object->Unk_10f2bea0(Value);
        return true;
    }
    return false;
}
