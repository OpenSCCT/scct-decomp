// unidentified.cpp -- functions of the level code that belong to no identified class

// The class and its member are named for what the function does. Callers push a first argument
// that it does not read.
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
