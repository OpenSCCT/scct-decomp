// versus_poly_init.inl -- FPoly::Init, for the sources that compile it inline (Versus)

extern const FVector &GMath_Zero;

inline void FPoly::Init()
{
    Base = GMath_Zero;
    Normal = GMath_Zero;
    PolyFlags = 0;
    unk_dc = 0;
    NumVertices = 0;
}
