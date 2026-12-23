// primitive.cpp -- virtual function 31 of UPrimitive.

// File offset 0x72320, VA 0x10972320: it copies the three words at offset 0xe8 of its second
// argument into the object its first argument points to, and returns the first argument. It does
// not use this. The class, struct, method and parameter names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10972320_Triple
{
    int unk_00;
    int unk_04;
    int unk_08;
};

struct UnkType_10972320_Source
{
    unsigned char unk_00[0xe8];     // not read by this function
    UnkType_10972320_Triple unk_e8; // copied by this function
};

class UnkType_10972320
{
public:
    UnkType_10972320_Triple *UnkCopyTriple(UnkType_10972320_Triple *Out,
                                           const UnkType_10972320_Source *Source) const;
};

// UnkType_10972320::UnkCopyTriple
UnkType_10972320_Triple *
UnkType_10972320::UnkCopyTriple(UnkType_10972320_Triple *Out,
                                const UnkType_10972320_Source *Source) const
{
    *Out = Source->unk_e8;
    return Out;
}

// Method at VA 0x10972710: passes its archive argument to the method at VA 0x10cd9030, the member
// at 0x28 to the free function at VA 0x109724f0, and then the four values from 0x44 to 0x50 (four
// bytes each) to virtual slot 1 (vtable offset 0x04) of the archive that function returns. The
// class, member and method names are invented; the offsets, the slot and the addresses are the
// binary's.

class UnkType_109724f0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

class UnkType_109724f0_Plane
{
public:
    float X;
    float Y;
    float Z;
    float W;
};

inline UnkType_109724f0_Archive& operator<<(UnkType_109724f0_Archive& Archive, float& Value)
{
    Archive.VirtualSlot1(&Value, 4);
    return Archive;
}

inline UnkType_109724f0_Archive& operator<<(UnkType_109724f0_Archive& Archive,
                                            UnkType_109724f0_Plane& Plane)
{
    return Archive << Plane.X << Plane.Y << Plane.Z << Plane.W;
}

class UnkType_10972710_28
{
public:
    int unk_00;
};

UnkType_109724f0_Archive& Unk_109724f0(UnkType_109724f0_Archive& Archive,
                                       UnkType_10972710_28& Value);

class UnkType_10972710
{
public:
    void Unk_10972710(UnkType_109724f0_Archive& Archive);
    void Unk_10cd9030(UnkType_109724f0_Archive& Archive);

private:
    unsigned char unk_00[0x28];
    UnkType_10972710_28 unk_28;
    unsigned char unk_2c[0x44 - 0x2c];
    UnkType_109724f0_Plane unk_44;
};

// UnkType_10972710::Unk_10972710
void UnkType_10972710::Unk_10972710(UnkType_109724f0_Archive& Archive)
{
    Unk_10cd9030(Archive);
    Unk_109724f0(Archive, unk_28) << unk_44;
}
