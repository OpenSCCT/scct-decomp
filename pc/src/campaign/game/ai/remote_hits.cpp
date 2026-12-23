// remote_hits.cpp -- virtual function 167 of AESRAElectrostatic.

// File offset 0x5a4c0, VA 0x1095a4c0: it returns 0 when its pointer argument is null. Otherwise it
// stores in that argument this object's pointer at offset 0x2fc, or this object when that pointer
// is null, and returns 1. The class, method and parameter names are invented; the offset and the
// bytes are the binary's.

class UnkType_1095a4c0
{
public:
    int UnkGetOwner(void **Out, int Second);

private:
    unsigned char unk_00[0x2fc];    // not read by this function
    void *unk_2fc;                  // pointer, tested against zero
};

// UnkType_1095a4c0::UnkGetOwner
int UnkType_1095a4c0::UnkGetOwner(void **Out, int Second)
{
    if ( Out == 0 )
    {
        return 0;
    }
    if ( unk_2fc != 0 )
    {
        *Out = unk_2fc;
    }
    else
    {
        *Out = this;
    }
    return 1;
}

// File offset 0x5a960, VA 0x1095a960: it returns 0 when its pointer argument is null. Otherwise it
// stores in that argument this object's pointer at offset 0x2fc, or this object when that pointer
// is null, and returns 1. The class, method and parameter names are invented; the offset and the
// bytes are the binary's.

class UnkType_1095a960
{
public:
    int UnkGetOwner(void **Out, int Second);

private:
    unsigned char unk_00[0x2fc];    // not read by this function
    void *unk_2fc;                  // pointer, tested against zero
};

// UnkType_1095a960::UnkGetOwner
int UnkType_1095a960::UnkGetOwner(void **Out, int Second)
{
    if ( Out == 0 )
    {
        return 0;
    }
    if ( unk_2fc != 0 )
    {
        *Out = unk_2fc;
    }
    else
    {
        *Out = this;
    }
    return 1;
}

// File offset 0x5aee0, VA 0x1095aee0: it returns 0 when its pointer argument is null. Otherwise,
// when the pointer at offset 0x2fc is set and the second argument is zero, it stores that pointer
// in the first argument; in every other case it stores this object. It returns 1 in the non-null
// case. The class, method and parameter names are invented; the offset and the bytes are the
// binary's.

class UnkType_1095aee0
{
public:
    int UnkGetOwnerUnless(void **Out, int Second);

private:
    unsigned char unk_00[0x2fc];    // not read by this function
    void *unk_2fc;                  // pointer, tested against zero
};

// UnkType_1095aee0::UnkGetOwnerUnless
int UnkType_1095aee0::UnkGetOwnerUnless(void **Out, int Second)
{
    if ( Out == 0 )
    {
        return 0;
    }
    if ( unk_2fc != 0 && Second == 0 )
    {
        *Out = unk_2fc;
        return 1;
    }
    *Out = this;
    return 1;
}

// File offset 0x5af20, VA 0x1095af20: it returns 0 when its pointer argument is null. Otherwise,
// when the pointer at offset 0x2fc is set, it stores that pointer in the argument, and it returns
// 1. The class, method and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_1095af20
{
public:
    int UnkGetOwnerIfSet(void **Out);

private:
    unsigned char unk_00[0x2fc];    // not read by this function
    void *unk_2fc;                  // pointer, tested against zero
};

// UnkType_1095af20::UnkGetOwnerIfSet
int UnkType_1095af20::UnkGetOwnerIfSet(void **Out)
{
    if ( Out == 0 )
    {
        return 0;
    }
    if ( unk_2fc != 0 )
    {
        *Out = unk_2fc;
    }
    return 1;
}
