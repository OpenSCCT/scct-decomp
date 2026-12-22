// versus_math_zero_link.cpp -- link context: the pointer to the zero vector, with its address taken
//
// Never a unit of its own. The link moves a load of GZeroVector over stores to other objects
// only when nothing in the program takes the address of the pointer. Retail keeps the order of
// the source, which means that some other object file takes it. guess: which one is not known.
struct FVector {
    float X, Y, Z;
};

static FVector ZeroVector;
FVector *GZeroVector = &ZeroVector;         // RVA 0x3cacc0

void Escape(void *);
void Driver_ZeroVectorAddress()
{
    Escape(&GZeroVector);
}
