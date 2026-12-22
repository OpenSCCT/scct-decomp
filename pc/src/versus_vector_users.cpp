// versus_vector_users.cpp -- an ordinary caller of FVector, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold the two functions to
// the ordinary member convention when everything else is generated at link time.

typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;

    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const;
    FLOAT Size() const;
};

FLOAT GetDistance(const FVector &A, const FVector &B)
{
    return (A - B).Size();
}
