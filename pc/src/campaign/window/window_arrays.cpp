// window_arrays.cpp -- an array of plain characters that the log window keeps for the time of a function
//
// The name TArray is that of Versus. The element type is the tag of the array's allocations.
#include "window.h"

// TArray<ANSICHAR>::~TArray: lets go of the memory of the array.
template TArray<ANSICHAR>::~TArray();
