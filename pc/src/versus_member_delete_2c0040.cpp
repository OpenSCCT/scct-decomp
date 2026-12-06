// versus_member_delete_2c0040.cpp -- a member that deletes an object it points to

class UnkType_10bc0040_Target
{
public:
    virtual ~UnkType_10bc0040_Target();
};

class UnkType_10bc0040
{
public:
    void UnkFunc_10bc0040();

private:
    UnkType_10bc0040_Target *Target;
};

// UnkType_10bc0040::UnkFunc_10bc0040
void UnkType_10bc0040::UnkFunc_10bc0040()
{
    delete Target;
}
