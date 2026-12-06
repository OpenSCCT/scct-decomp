// versus_member_delete_26abc0.cpp -- a member that deletes an object it points to

class UnkType_10b6abc0_Target
{
public:
    virtual ~UnkType_10b6abc0_Target();
};

class UnkType_10b6abc0
{
public:
    void UnkFunc_10b6abc0();

private:
    unsigned char unk_00[0x4];
    UnkType_10b6abc0_Target *Target;
};

// UnkType_10b6abc0::UnkFunc_10b6abc0
void UnkType_10b6abc0::UnkFunc_10b6abc0()
{
    delete Target;
}
