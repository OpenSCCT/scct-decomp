// hk_world_listeners.cpp -- functions at file offsets 0x563600 to 0x566ff0.

// Function at VA 0x10e63600: passes Owner to the second virtual method of every listener in Owner's
// pointer array at 0x7c (last first), and of the listener object at 0x08 of every entry in the
// pointer arrays at 0x88 and 0x94 (first first), skipping null entries. All names are invented; the
// addresses are the binary's.

class UnkType_10e63600;

class UnkType_10e63600_Listener
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(UnkType_10e63600* Owner);
};

struct UnkType_10e63600_Entry
{
    int unk_00;
    int unk_04;
    UnkType_10e63600_Listener unk_08;
};

class UnkType_10e63600
{
public:
    int unk_00[0x7c / 4];
    UnkType_10e63600_Listener** unk_7c;
    int unk_80;
    int unk_84;
    UnkType_10e63600_Entry** unk_88;
    int unk_8c;
    int unk_90;
    UnkType_10e63600_Entry** unk_94;
    int unk_98;
};

// Unk_10e63600
void Unk_10e63600(UnkType_10e63600* Owner)
{
    int Index;

    for ( Index = Owner->unk_80 - 1; Index >= 0; Index-- )
    {
        UnkType_10e63600_Listener* Listener = Owner->unk_7c[Index];

        if ( Listener )
        {
            Listener->VirtualSlot1(Owner);
        }
    }
    for ( Index = 0; Index < Owner->unk_8c; Index++ )
    {
        UnkType_10e63600_Entry* Entry = Owner->unk_88[Index];

        if ( Entry )
        {
            Entry->unk_08.VirtualSlot1(Owner);
        }
    }
    for ( Index = 0; Index < Owner->unk_98; Index++ )
    {
        UnkType_10e63600_Entry* Entry = Owner->unk_94[Index];

        if ( Entry )
        {
            Entry->unk_08.VirtualSlot1(Owner);
        }
    }
}

// Function at VA 0x10e63690: passes Owner to the third virtual method of every listener in Owner's
// pointer array at 0x7c (last first), and of the listener object at 0x08 of every entry in the
// pointer arrays at 0x88 and 0x94 (first first), skipping null entries. All names are invented; the
// addresses are the binary's.

class UnkType_10e63690;

class UnkType_10e63690_Listener
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(UnkType_10e63690* Owner);
};

struct UnkType_10e63690_Entry
{
    int unk_00;
    int unk_04;
    UnkType_10e63690_Listener unk_08;
};

class UnkType_10e63690
{
public:
    int unk_00[0x7c / 4];
    UnkType_10e63690_Listener** unk_7c;
    int unk_80;
    int unk_84;
    UnkType_10e63690_Entry** unk_88;
    int unk_8c;
    int unk_90;
    UnkType_10e63690_Entry** unk_94;
    int unk_98;
};

// Unk_10e63690
void Unk_10e63690(UnkType_10e63690* Owner)
{
    int Index;

    for ( Index = Owner->unk_80 - 1; Index >= 0; Index-- )
    {
        UnkType_10e63690_Listener* Listener = Owner->unk_7c[Index];

        if ( Listener )
        {
            Listener->VirtualSlot2(Owner);
        }
    }
    for ( Index = 0; Index < Owner->unk_8c; Index++ )
    {
        UnkType_10e63690_Entry* Entry = Owner->unk_88[Index];

        if ( Entry )
        {
            Entry->unk_08.VirtualSlot2(Owner);
        }
    }
    for ( Index = 0; Index < Owner->unk_98; Index++ )
    {
        UnkType_10e63690_Entry* Entry = Owner->unk_94[Index];

        if ( Entry )
        {
            Entry->unk_08.VirtualSlot2(Owner);
        }
    }
}

// Function at VA 0x10e66f60: passes First and Second to the second virtual method of every listener
// in Owner's pointer array at 0x9c (last first, skipping null entries), then removes the null
// entries from the array, closing each gap. All names are invented; the addresses are the binary's.

class UnkType_10e66f60_Listener
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(int First, int Second);
};

struct UnkType_10e66f60_Array
{
    UnkType_10e66f60_Listener** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e66f60_Array::Remove
    // guess: removes the entry at Index, moving the later entries down.
    void Remove(int Index)
    {
        unk_04--;
        for ( int Later = Index; Later < unk_04; Later++ )
        {
            unk_00[Later] = unk_00[Later + 1];
        }
    }
};

class UnkType_10e66f60
{
public:
    int unk_00[0x9c / 4];
    UnkType_10e66f60_Array unk_9c;
};

// Unk_10e66f60
void Unk_10e66f60(UnkType_10e66f60* Owner, int First, int Second)
{
    int Index;

    for ( Index = Owner->unk_9c.unk_04 - 1; Index >= 0; Index-- )
    {
        UnkType_10e66f60_Listener* Listener = Owner->unk_9c.unk_00[Index];

        if ( Listener )
        {
            Listener->VirtualSlot1(First, Second);
        }
    }
    for ( Index = Owner->unk_9c.unk_04 - 1; Index >= 0; Index-- )
    {
        if ( Owner->unk_9c.unk_00[Index] == 0 )
        {
            Owner->unk_9c.Remove(Index);
        }
    }
}

// Function at VA 0x10e66ff0: passes First and Second to the second virtual method of every listener
// in Owner's pointer array at 0xa8 (last first, skipping null entries), then removes the null
// entries from the array, closing each gap. All names are invented; the addresses are the binary's.

class UnkType_10e66ff0_Listener
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(int First, int Second);
};

struct UnkType_10e66ff0_Array
{
    UnkType_10e66ff0_Listener** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e66ff0_Array::Remove
    // guess: removes the entry at Index, moving the later entries down.
    void Remove(int Index)
    {
        unk_04--;
        for ( int Later = Index; Later < unk_04; Later++ )
        {
            unk_00[Later] = unk_00[Later + 1];
        }
    }
};

class UnkType_10e66ff0
{
public:
    int unk_00[0xa8 / 4];
    UnkType_10e66ff0_Array unk_a8;
};

// Unk_10e66ff0
void Unk_10e66ff0(UnkType_10e66ff0* Owner, int First, int Second)
{
    int Index;

    for ( Index = Owner->unk_a8.unk_04 - 1; Index >= 0; Index-- )
    {
        UnkType_10e66ff0_Listener* Listener = Owner->unk_a8.unk_00[Index];

        if ( Listener )
        {
            Listener->VirtualSlot1(First, Second);
        }
    }
    for ( Index = Owner->unk_a8.unk_04 - 1; Index >= 0; Index-- )
    {
        if ( Owner->unk_a8.unk_00[Index] == 0 )
        {
            Owner->unk_a8.Remove(Index);
        }
    }
}
