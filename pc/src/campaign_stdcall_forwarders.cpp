// Stdcall aliases for existing Campaign object operations. Names are invented.
class UnkType_10eeba40;
class UnkType_10eec210;
class UnkType_10eec260;
class UnkType_10f290b0;
class UnkType_10f2be70;
class UnkType_10f2be80;
class UnkType_10f2be90;
class UnkType_10f2bea0;

bool __stdcall Unk_10eeba40(UnkType_10eeba40* object);
bool __stdcall Unk_10eec210(UnkType_10eec210* object, int value);
bool __stdcall Unk_10eec260(UnkType_10eec260* object, int value);
bool __stdcall Unk_10f281c0(UnkType_10f290b0* object, int value);
bool __stdcall Unk_10f282c0(UnkType_10f2be70* object, int value);
bool __stdcall Unk_10f282e0(UnkType_10f2be80* object, int value);
bool __stdcall Unk_10f28300(UnkType_10f2be90* object, int value);
bool __stdcall Unk_10f28320(UnkType_10f2bea0* object, int value);

bool __stdcall Alias_10eeb5d0(UnkType_10eeba40* object)
{
    return Unk_10eeba40(object);
}

bool __stdcall Alias_10eeb770(UnkType_10eec210* object, int value)
{
    return Unk_10eec210(object, value);
}

bool __stdcall Alias_10eeb790(UnkType_10eec260* object, int value)
{
    return Unk_10eec260(object, value);
}

bool __stdcall Alias_10f27f40(UnkType_10f290b0* object, int value)
{
    return Unk_10f281c0(object, value);
}

bool __stdcall Alias_10f27fa0(UnkType_10f2be70* object, int value)
{
    return Unk_10f282c0(object, value);
}

bool __stdcall Alias_10f27fb0(UnkType_10f2be80* object, int value)
{
    return Unk_10f282e0(object, value);
}

bool __stdcall Alias_10f27fc0(UnkType_10f2be90* object, int value)
{
    return Unk_10f28300(object, value);
}

bool __stdcall Alias_10f27fd0(UnkType_10f2bea0* object, int value)
{
    return Unk_10f28320(object, value);
}
