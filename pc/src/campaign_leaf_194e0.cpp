// campaign_leaf_194e0.cpp -- three thiscall forwarders at VAs 0x109194e0, 0x1091cb30 and
// 0x1091cba0, each jumping to the function at VA 0x10919210 with ECX unchanged. Their callers at
// 0x1091cb40, 0x1091cb00 and 0x1091cb70 respectively make the direct calls. The class and method
// names are invented; the entry points and destinations come from the binary.

class UnkType_10919210
{
public:
    void Unk_10919210();
    void Unk_109194e0();
    void Unk_1091cb30();
    void Unk_1091cba0();
};

// UnkType_10919210::Unk_109194e0
void UnkType_10919210::Unk_109194e0()
{
    Unk_10919210();
}

// UnkType_10919210::Unk_1091cb30
void UnkType_10919210::Unk_1091cb30()
{
    Unk_10919210();
}

// UnkType_10919210::Unk_1091cba0
void UnkType_10919210::Unk_1091cba0()
{
    Unk_10919210();
}
