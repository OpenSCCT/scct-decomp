// versus_sbase_ledge_operators.cpp -- the vector operators the ledge search calls, linked in as
// context
//
// Compiled without /GL, as retail's copies are: the link can neither inline the two operators nor
// change how they are called. The calls in GetDistance hold the functions of
// versus_sbase_ledge_link.cpp to the ordinary convention too.

typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const;
    FVector operator-(const FVector &V) const;
    friend FVector operator*(FLOAT Scale, const FVector &V);
    FLOAT Size() const;
    unsigned long Normalize();
};

// operator*
FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

// FVector::operator+
FVector FVector::operator+(const FVector &V) const
{
    return FVector(X + V.X, Y + V.Y, Z + V.Z);
}

// FVector::operator-
FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}

FLOAT GetDistance(const FVector &A, const FVector &B)
{
    FVector Offset = A - B + 2.0f * B;
    Offset.Normalize();
    return Offset.Size();
}
