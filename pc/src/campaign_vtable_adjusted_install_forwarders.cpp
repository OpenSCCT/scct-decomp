// campaign_vtable_adjusted_install_forwarders.cpp -- writes a table and forwards a base pointer


class UnkType_10d6e780
{
public:
    void UnkTarget();
};

class UnkType_10d6feb0
{
public:
    void UnkTarget();
};

class UnkType_10d91520
{
public:
    void UnkTarget();
};

class UnkType_10d77760
{
public:
    void* VTable;
    void Unk_10d77760();
};

void UnkType_10d77760::Unk_10d77760()
{
    VTable = reinterpret_cast<void*>(0x1113bcfc);
    UnkType_10d6e780* Target =
        reinterpret_cast<UnkType_10d6e780*>(reinterpret_cast<unsigned char*>(this) + 0x4);
    Target->UnkTarget();
}

class UnkType_10d789e0
{
public:
    void* VTable;
    void Unk_10d789e0();
};

void UnkType_10d789e0::Unk_10d789e0()
{
    VTable = reinterpret_cast<void*>(0x1113bcfc);
    UnkType_10d6feb0* Target =
        reinterpret_cast<UnkType_10d6feb0*>(reinterpret_cast<unsigned char*>(this) + 0x4);
    Target->UnkTarget();
}

class UnkType_10dd2760
{
public:
    void* VTable;
    void Unk_10dd2760();
};

void UnkType_10dd2760::Unk_10dd2760()
{
    VTable = reinterpret_cast<void*>(0x11144920);
    UnkType_10d91520* Target =
        reinterpret_cast<UnkType_10d91520*>(reinterpret_cast<unsigned char*>(this) + 0x8);
    Target->UnkTarget();
}
