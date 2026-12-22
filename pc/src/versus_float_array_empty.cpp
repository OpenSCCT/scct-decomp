// versus_float_array_empty.cpp -- emptying an array of numbers
typedef int INT;
typedef float FLOAT;

class FArray {
public:
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    void Empty(INT Slack = 0);
};

// TArray::Empty
template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    FArray::Empty(sizeof(T), Slack);
}
template void TArray<FLOAT>::Empty(INT Slack);

// Scaffolding for the link, not part of the unit.
void Driver_Empty(TArray<FLOAT> *First, TArray<FLOAT> *Second, INT Slack)
{
    First->Empty(Slack);
    Second->Empty();
}
