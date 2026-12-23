// leaf_0a8550.cpp -- a test of a flag that belongs to no identified class. It returns
// Its second argument masked with 2. The first argument is pushed by callers and never read. The
// class and method names are invented; the offset and the bytes come from the binary.

class FFlagTest
{
public:
    int HasSecondFlag(int Unused, int Flags);
};

// FFlagTest::HasSecondFlag
int FFlagTest::HasSecondFlag(int Unused, int Flags)
{
    return Flags & 2;
}
