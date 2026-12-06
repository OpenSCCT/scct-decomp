// versus_member_delete_24c430.cpp -- a member that deletes an object it points to

class UnkType_10b4c430_Target
{
public:
    virtual ~UnkType_10b4c430_Target();
};

class UnkType_10b4c430
{
public:
    void UnkFunc_10b4c430();

private:
    unsigned char unk_00[0x8];
    UnkType_10b4c430_Target *Target;
};

// UnkType_10b4c430::UnkFunc_10b4c430
void UnkType_10b4c430::UnkFunc_10b4c430()
{
    delete Target;
}
