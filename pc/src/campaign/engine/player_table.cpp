// player_table.cpp -- functions at file offsets 0x145a20 to 0x145e20.

// When the entry at the index given by the first argument is set, stores the second argument at its
// offset 0x04 and 0 at its offset 0x00. File offset 0x145a20, VA 0x10a45a20. The class and method
// names are invented; the offsets are the binary's, and the entry type is a guess.

class UnkEntry_10a45a20;

class UnkType_10a45a20
{
public:
    void UnkMethod_10a45a20(unsigned char Index, int Value);

private:
    UnkEntry_10a45a20 **unk_00;     // guess: array of pointers to entries
};

class UnkEntry_10a45a20
{
public:
    unsigned char unk_00;
    int unk_04;
};

// UnkType_10a45a20::UnkMethod_10a45a20
void UnkType_10a45a20::UnkMethod_10a45a20(unsigned char Index, int Value)
{
    if ( unk_00[Index] != 0 )
    {
        unk_00[Index]->unk_04 = Value;
        unk_00[Index]->unk_00 = 0;
    }
}

// Stores Value at offset 0x04 and Flag at offset 0x00 of the entry at Index in the array at offset
// 0x00 of this, when that entry is set. File offset 0x145a80, VA 0x10a45a80. The class and method
// names are invented; the offsets are the binary's, and the entry type and the argument types are
// guesses.

class UnkEntry_10a45a80;

class UnkType_10a45a80
{
public:
    void UnkMethod_10a45a80(unsigned char Index, int Value, unsigned char Flag);

private:
    UnkEntry_10a45a80 **unk_00;     // guess: array of pointers to entries
};

class UnkEntry_10a45a80
{
public:
    unsigned char unk_00;
    int unk_04;
};

// UnkType_10a45a80::UnkMethod_10a45a80
void UnkType_10a45a80::UnkMethod_10a45a80(unsigned char Index, int Value, unsigned char Flag)
{
    UnkEntry_10a45a80 *entry = unk_00[Index];

    if ( entry )
    {
        entry->unk_04 = Value;
        entry->unk_00 = Flag;
    }
}

// When the byte argument is below the count at offset 0x04 of this, sets bits in the link objects
// of the entry at that index in the array at offset 0x00, and stores the second argument at offset
// 0x01 of the entry. File offset 0x145aa0, VA 0x10a45aa0. The class and method names are invented;
// the offsets are the binary's, and the object types are guesses.

class UnkLink_10a45aa0;
class UnkNode_10a45aa0;
class UnkEntry_10a45aa0;

class UnkType_10a45aa0
{
public:
    void UnkMethod_10a45aa0(unsigned char Index, unsigned char Value);

private:
    UnkEntry_10a45aa0 **unk_00;     // guess: array of pointers to entries
    int unk_04;                     // count of entries
};

class UnkEntry_10a45aa0
{
public:
    unsigned char unk_00;           // not written by this function
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char unk_03;           // not written by this function
    UnkLink_10a45aa0 *unk_04;       // guess: pointer to a link object
};

class UnkLink_10a45aa0
{
public:
    unsigned char unk_00[0x2b4];    // not read by this function
    UnkNode_10a45aa0 *unk_2b4;      // guess: pointer to a node
    unsigned char unk_2b8[0x1c4];   // not read by this function
    unsigned int unk_47c;
};

class UnkNode_10a45aa0
{
public:
    unsigned char unk_00[0x30];     // not read by this function
    unsigned int unk_30;
};

// UnkType_10a45aa0::UnkMethod_10a45aa0
void UnkType_10a45aa0::UnkMethod_10a45aa0(unsigned char Index, unsigned char Value)
{
    if ( Index < unk_04 )
    {
        unk_00[Index]->unk_04->unk_47c |= 4;
        unk_00[Index]->unk_04->unk_2b4->unk_30 |= 0x80;
        unk_00[Index]->unk_02 |= 2;
        unk_00[Index]->unk_01 = Value;
    }
}

// Returns the dword at offset 0x04 of the object that the pointer at offset 0x00 of the object at
// offset 0x00 of this points to. File offset 0x145af0, VA 0x10a45af0. The class and method names
// are invented; the offsets are the binary's, and the pointee types are guesses.

class UnkTarget_10a45af0;
class UnkLink_10a45af0;

class UnkType_10a45af0
{
public:
    int UnkMethod_10a45af0();

private:
    UnkLink_10a45af0 *unk_00;       // guess: pointer to a link object
};

class UnkLink_10a45af0
{
public:
    UnkTarget_10a45af0 *unk_00;     // guess: pointer to another object
};

class UnkTarget_10a45af0
{
public:
    unsigned char unk_00[4];        // not read by this function
    int unk_04;
};

// UnkType_10a45af0::UnkMethod_10a45af0
int UnkType_10a45af0::UnkMethod_10a45af0()
{
    return unk_00->unk_00->unk_04;
}

// Returns the dword at offset 0x04 of the entry at Index in the array of pointers at offset 0x00 of
// this, when Index is below the value at offset 0x04, otherwise 0. File offset 0x145b00, VA
// 0x10a45b00. The class and method names are invented; the offsets are the binary's, and the entry
// type is a guess.

class UnkTarget_10a45b00;

class UnkType_10a45b00
{
public:
    int UnkMethod_10a45b00(unsigned char Index);

private:
    UnkTarget_10a45b00 **unk_00;    // guess: array of pointers to entries
    int unk_04;                     // compared with Index
};

class UnkTarget_10a45b00
{
public:
    unsigned char unk_00[4];        // not read by this function
    int unk_04;
};

// UnkType_10a45b00::UnkMethod_10a45b00
int UnkType_10a45b00::UnkMethod_10a45b00(unsigned char Index)
{
    if ( Index < unk_04 )
    {
        return unk_00[Index]->unk_04;
    }
    return 0;
}

// Returns the dword at offset 0x04 of the first entry in the array at offset 0x00 of this whose
// first byte equals the argument, or 0 when none does. File offset 0x145b50, VA 0x10a45b50. The
// class and method names are invented; the offsets are the binary's, and the entry type is a guess.

class UnkEntry_10a45b50;

class UnkType_10a45b50
{
public:
    int UnkMethod_10a45b50(unsigned char Key);

private:
    UnkEntry_10a45b50 **unk_00;     // guess: array of pointers to entries
    int unk_04;                     // count of entries
};

class UnkEntry_10a45b50
{
public:
    unsigned char unk_00;
    unsigned char unk_01[3];        // not read by this function
    int unk_04;
};

// UnkType_10a45b50::UnkMethod_10a45b50
int UnkType_10a45b50::UnkMethod_10a45b50(unsigned char Key)
{
    int i;

    for ( i = 0; i < unk_04; i++ )
    {
        if ( unk_00[i]->unk_00 == Key )
        {
            return unk_00[i]->unk_04;
        }
    }
    return 0;
}

// Returns the dword at offset 0x04 of the first entry in the array at offset 0x00 of this whose
// dword at offset 0x08 equals the argument, or 0 when none does. File offset 0x145b90, VA
// 0x10a45b90. The class and method names are invented; the offsets are the binary's, and the entry
// type is a guess.

class UnkEntry_10a45b90;

class UnkType_10a45b90
{
public:
    int UnkMethod_10a45b90(int Value);

private:
    UnkEntry_10a45b90 **unk_00;     // guess: array of pointers to entries
    int unk_04;                     // count of entries
};

class UnkEntry_10a45b90
{
public:
    unsigned char unk_00[4];        // not read by this function
    int unk_04;
    int unk_08;
};

// UnkType_10a45b90::UnkMethod_10a45b90
int UnkType_10a45b90::UnkMethod_10a45b90(int Value)
{
    int i;

    for ( i = 0; i < unk_04; i++ )
    {
        if ( unk_00[i]->unk_08 == Value )
        {
            return unk_00[i]->unk_04;
        }
    }
    return 0;
}

// Returns the dword at offset 0x08 of the entry at Index in the array of pointers at offset 0x00 of
// this, when Index is below the value at offset 0x04, otherwise 0. File offset 0x145bf0, VA
// 0x10a45bf0. The class and method names are invented; the offsets are the binary's, and the entry
// type is a guess.

class UnkTarget_10a45bf0;

class UnkType_10a45bf0
{
public:
    int UnkMethod_10a45bf0(unsigned char Index);

private:
    UnkTarget_10a45bf0 **unk_00;    // guess: array of pointers to entries
    int unk_04;                     // compared with Index
};

class UnkTarget_10a45bf0
{
public:
    unsigned char unk_00[8];        // not read by this function
    int unk_08;
};

// UnkType_10a45bf0::UnkMethod_10a45bf0
int UnkType_10a45bf0::UnkMethod_10a45bf0(unsigned char Index)
{
    if ( Index < unk_04 )
    {
        return unk_00[Index]->unk_08;
    }
    return 0;
}

// Returns the dword at offset 0x08 of the first entry in the array at offset 0x00 of this whose
// first byte equals the argument, or 0 when none does. File offset 0x145c10, VA 0x10a45c10. The
// class and method names are invented; the offsets are the binary's, and the entry type is a guess.

class UnkEntry_10a45c10;

class UnkType_10a45c10
{
public:
    int UnkMethod_10a45c10(unsigned char Key);

private:
    UnkEntry_10a45c10 **unk_00;     // guess: array of pointers to entries
    int unk_04;                     // count of entries
};

class UnkEntry_10a45c10
{
public:
    unsigned char unk_00;
    unsigned char unk_01[3];        // not read by this function
    int unk_04;
    int unk_08;
};

// UnkType_10a45c10::UnkMethod_10a45c10
int UnkType_10a45c10::UnkMethod_10a45c10(unsigned char Key)
{
    int i;

    for ( i = 0; i < unk_04; i++ )
    {
        if ( unk_00[i]->unk_00 == Key )
        {
            return unk_00[i]->unk_08;
        }
    }
    return 0;
}

// Returns the dword at offset 0x08 of the first entry in the array at offset 0x00 of this whose
// dword at offset 0x04 equals the argument, or 0 when none does. File offset 0x145c50, VA
// 0x10a45c50. The class and method names are invented; the offsets are the binary's, and the entry
// type is a guess.

class UnkEntry_10a45c50;

class UnkType_10a45c50
{
public:
    int UnkMethod_10a45c50(int Value);

private:
    UnkEntry_10a45c50 **unk_00;     // guess: array of pointers to entries
    int unk_04;                     // count of entries
};

class UnkEntry_10a45c50
{
public:
    unsigned char unk_00[4];        // not read by this function
    int unk_04;
    int unk_08;
};

// UnkType_10a45c50::UnkMethod_10a45c50
int UnkType_10a45c50::UnkMethod_10a45c50(int Value)
{
    int i;

    for ( i = 0; i < unk_04; i++ )
    {
        if ( unk_00[i]->unk_04 == Value )
        {
            return unk_00[i]->unk_08;
        }
    }
    return 0;
}

// Returns the byte that the array of pointers at offset 0x00 of this holds at Index, or -1 when
// Index is past the count at offset 0x04. File offset 0x145e20, VA 0x10a45e20. The class and method
// names are invented; the offsets are the binary's, and the element types are guesses.

class UnkType_10a45e20
{
public:
    char UnkMethod_10a45e20(int Index);

private:
    char **unk_00;                  // guess: array of pointers to bytes
    int unk_04;                     // count of entries
};

// UnkType_10a45e20::UnkMethod_10a45e20
char UnkType_10a45e20::UnkMethod_10a45e20(int Index)
{
    if ( Index > unk_04 - 1 )
    {
        return -1;
    }
    return *unk_00[Index];
}
