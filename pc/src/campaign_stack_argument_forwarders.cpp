// campaign_stack_argument_forwarders.cpp -- replaces one forwarded stack argument

class UnkType_1104ab40
{
public:
    void UnkTarget(int Value0, int Value1, int Value2);
    void Unk_1104ab40(int Value0, int Value1, int Value2);
};

void UnkType_1104ab40::Unk_1104ab40(int Value0, int Value1, int Value2)
{
    UnkTarget(Value0, Value1, 1);
}

class UnkType_1104ab50
{
public:
    void UnkTarget(int Value0, int Value1);
    void Unk_1104ab50(int Value0, int Value1);
};

void UnkType_1104ab50::Unk_1104ab50(int Value0, int Value1)
{
    UnkTarget(Value0, 1);
}

class UnkType_1104ac10
{
public:
    void UnkTarget(int Value0, int Value1, int Value2, int Value3);
    void Unk_1104ac10(int Value0, int Value1, int Value2, int Value3);
};

void UnkType_1104ac10::Unk_1104ac10(int Value0, int Value1, int Value2, int Value3)
{
    UnkTarget(Value0, Value1, Value2, 1);
}
