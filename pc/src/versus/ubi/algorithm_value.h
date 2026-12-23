// algorithm_value.h -- the values the algorithms of the ubi.com library work with, and their callback

#ifndef VERSUS_UBI_ALGORITHM_VALUE_H
#define VERSUS_UBI_ALGORITHM_VALUE_H

// AlgorithmValue: a value an algorithm takes or gives back.
struct AlgorithmValue {
    enum { Number = 0 };

    int Type;
    int Value;
};

typedef void ( __stdcall* AlgorithmCallback )( void* UserData, unsigned int CallId, int Result,
    AlgorithmValue* Values, int Count );

#endif
