// simple_array_users.cpp -- an ordinary caller of the two-field array's destructor
class FSimpleArray {
public:
    ~FSimpleArray();
};

void DestroySimpleStorage(FSimpleArray *Array)
{
    Array->~FSimpleArray();
}
