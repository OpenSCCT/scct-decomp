// plane_array.h -- the array of planes that a viewport resets when it has drawn them (Versus)
#ifndef VERSUS_MATH_PLANE_ARRAY_H
#define VERSUS_MATH_PLANE_ARRAY_H

// The includer brings FArray. Elements of 16 bytes; the name is a placeholder after the function.
class UnnamedPlaneArray_68dc0 : public FArray {
public:
    void Reset();                       // 0x68dc0: empty, with room for four
};

#endif
