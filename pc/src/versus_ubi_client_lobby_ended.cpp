// versus_ubi_client_lobby_ended.cpp -- a lobby event that the client passes on to its base
//
// The classes are those of versus_ubi_client.h, which gives this slot a parameter that the
// function does not take. Only the slot and the base's function are declared.

typedef int INT;

class FUbiEvents0 {
public:
    virtual void VirtualSlot0();
};

class FUbiEvents4 {
public:
    virtual void VirtualSlot0();
};

class FUbiEvents8 {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void UnkFunc_10a76ae0();
};

class FUbiClientBase : public FUbiEvents0, public FUbiEvents4, public FUbiEvents8 {
public:
    INT UnkFunc_10b3c930();
};

class FUbiClient : public FUbiClientBase {
public:
    virtual void UnkFunc_10a76ae0();
};

// 0x176ae0: FUbiClient::UnkFunc_10a76ae0
void FUbiClient::UnkFunc_10a76ae0()
{
    UnkFunc_10b3c930();
}
