// campaign_global_store_forwarders.cpp -- clears a global before forwarding

extern "C" unsigned int UnkGlobal_111f681c;

class UnkType_10985a40
{
public:
    void UnkTarget();
    void Unk_10985a40();
};

void UnkType_10985a40::Unk_10985a40()
{
    UnkGlobal_111f681c = 0;
    UnkTarget();
}
