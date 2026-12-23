// vertex_stream_elements.cpp -- functions at file offsets 0x694e0 to 0x69c80.

// Free function at VA 0x109694e0: serialises the object its second argument refers to through the
// archive its first argument refers to: the 12-byte members at 0x00 and 0x0c through the free
// function at VA 0x10969550, then the five values from 0x18 to 0x28 (four bytes each) through the
// archive method at VA 0x10967df0; returns the archive. The class, member and function names are
// invented; the offsets, the sizes and the addresses are the binary's.

class UnkType_109694e0_Archive
{
public:
    void Unk_10967df0(void* Data, int Size);
};

class UnkType_109694e0_Vector
{
public:
    float X;
    float Y;
    float Z;
};

UnkType_109694e0_Archive& Unk_10969550(UnkType_109694e0_Archive& Archive,
                                       UnkType_109694e0_Vector& Value);

class UnkType_109694e0
{
public:
    UnkType_109694e0_Vector unk_00;
    UnkType_109694e0_Vector unk_0c;
    float unk_18;
    float unk_1c;
    float unk_20;
    float unk_24;
    float unk_28;
};

// Unk_109694e0
UnkType_109694e0_Archive& Unk_109694e0(UnkType_109694e0_Archive& Archive, UnkType_109694e0& Value)
{
    UnkType_109694e0_Archive& Out = Unk_10969550(Unk_10969550(Archive, Value.unk_00), Value.unk_0c);
    Out.Unk_10967df0(&Value.unk_18, 4);
    Out.Unk_10967df0(&Value.unk_1c, 4);
    Out.Unk_10967df0(&Value.unk_20, 4);
    Out.Unk_10967df0(&Value.unk_24, 4);
    Out.Unk_10967df0(&Value.unk_28, 4);
    return Out;
}

// Free function at VA 0x10969550: serialises the three floats of the 12-byte value its second
// argument refers to, four bytes each, through the archive method at VA 0x10967df0; returns the
// archive. The class, member and function names are invented; the offsets, the size and the address
// are the binary's.

class UnkType_10969550_Archive
{
public:
    void Unk_10967df0(void* Data, int Size);
};

class UnkType_10969550_Vector
{
public:
    float X;
    float Y;
    float Z;
};

// Unk_10969550
UnkType_10969550_Archive& Unk_10969550(UnkType_10969550_Archive& Archive,
                                       UnkType_10969550_Vector& Value)
{
    Archive.Unk_10967df0(&Value.X, 4);
    Archive.Unk_10967df0(&Value.Y, 4);
    Archive.Unk_10967df0(&Value.Z, 4);
    return Archive;
}

// Free function at VA 0x10969c80: serialises the value its second argument refers to, four bytes at
// a time through the archive method at VA 0x10967df0: the floats at 0x00-0x08, the 12-byte vector
// at 0x0c and the floats at 0x18-0x24; returns the archive. The class, member and function names
// are invented; the offsets, the sizes and the address are the binary's.

class UnkType_069c80_Archive
{
public:
    void Unk_10967df0(void* Data, int Size);
};

class UnkType_069c80_Vector
{
public:
    float X;
    float Y;
    float Z;
};

inline UnkType_069c80_Archive& operator<<(UnkType_069c80_Archive& Archive,
                                            UnkType_069c80_Vector& Value)
{
    Archive.Unk_10967df0(&Value.X, 4);
    Archive.Unk_10967df0(&Value.Y, 4);
    Archive.Unk_10967df0(&Value.Z, 4);
    return Archive;
}

class UnkType_10969c80_Value
{
public:
    float unk_00;
    float unk_04;
    float unk_08;
    UnkType_069c80_Vector unk_0c;
    float unk_18;
    float unk_1c;
    float unk_20;
    float unk_24;
};

// Unk_10969c80
UnkType_069c80_Archive& Unk_10969c80(UnkType_069c80_Archive& Archive,
                                       UnkType_10969c80_Value& Value)
{
    Archive.Unk_10967df0(&Value.unk_00, 4);
    Archive.Unk_10967df0(&Value.unk_04, 4);
    Archive.Unk_10967df0(&Value.unk_08, 4);
    Archive << Value.unk_0c;
    Archive.Unk_10967df0(&Value.unk_18, 4);
    Archive.Unk_10967df0(&Value.unk_1c, 4);
    Archive.Unk_10967df0(&Value.unk_20, 4);
    Archive.Unk_10967df0(&Value.unk_24, 4);
    return Archive;
}
