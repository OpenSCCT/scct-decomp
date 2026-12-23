// float_array_empty.cpp -- emptying an array of numbers
#include "containers.h"

typedef int INT;
typedef float FLOAT;

// TArray::Empty
template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    FArray::Empty(sizeof(T), Slack);
}
template void TArray<FLOAT>::Empty(INT Slack);

// Scaffolding for the link, not part of the units.
void Driver_Empty(TArray<FLOAT> *First, TArray<FLOAT> *Second, INT Slack)
{
    First->Empty(Slack);
    Second->Empty(0);
}
