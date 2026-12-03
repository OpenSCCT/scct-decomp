// campaign_conditional_forwarders.cpp -- guarded and result-setting forwarders

class UnkType_10efcc20
{
public:
    void UnkTarget();
};

class UnkType_11032050
{
public:
    bool Unk_11032050();
};

bool UnkType_11032050::Unk_11032050()
{
    UnkType_10efcc20* Target =
        reinterpret_cast<UnkType_10efcc20*>(reinterpret_cast<unsigned char*>(this) + 0x0c);
    Target->UnkTarget();
    return true;
}

class UnkType_10f72746
{
public:
    void UnkTarget();
};

class UnkType_10f72787
{
public:
    int Unknown00;
    void Unk_10f72787();
};

void UnkType_10f72787::Unk_10f72787()
{
    if (Unknown00 != -1)
    {
        reinterpret_cast<UnkType_10f72746*>(this)->UnkTarget();
    }
}
