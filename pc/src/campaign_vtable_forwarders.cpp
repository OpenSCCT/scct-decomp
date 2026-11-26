// campaign_vtable_forwarders.cpp -- address-named methods that tail-call matched entries

#include "campaign_leaf_4f45e0.h"

class UnkType_10da0840
{
public:
    void Unk_10da0840(int Value);
    void Unk_10d9f0c0(int Value);
    void Unk_10da0880(int First, int Second, int Third);
    void Unk_10d9f0d0(int First, int Second, int Third);
};

class UnkType_10ddb2c0
{
public:
    void Unk_10ddb2c0(int Value);
    void Unk_10dc14c0(int Value);
};

// UnkType_10da0840::Unk_10da0840
void UnkType_10da0840::Unk_10da0840(int Value)
{
    Unk_10d9f0c0(Value);
}

// UnkType_10da0840::Unk_10da0880
void UnkType_10da0840::Unk_10da0880(int First, int Second, int Third)
{
    Unk_10d9f0d0(First, Second, Third);
}

// UnkType_10df45e0::Unk_10da0960
void UnkType_10df45e0::Unk_10da0960(UnkType_10df45e0_Object* Object, int Mode)
{
    Unk_10d83e90(Object, Mode);
}

// UnkType_10ddb2c0::Unk_10ddb2c0
void UnkType_10ddb2c0::Unk_10ddb2c0(int Value)
{
    Unk_10dc14c0(Value);
}
