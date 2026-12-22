// versus_geometric_element_serialize.cpp -- loading and saving a geometric element
//
// The elements' constructors run only here: the archive stores an element's kind first, and the
// kind picks the class to create.

struct FVector;
extern const FVector *GMath_Zero;
#define GEOMETRIC_ELEMENT_ZERO (*GMath_Zero)
#include "versus_geometric_element.h"

// Reads or writes an element by pointer, creating it when the archive loads.
FArchive &operator<<(FArchive &Ar, FGeometricElement *&Element)
{
    INT Kind;

    if (Ar.ArIsLoading) {
        Ar << Kind;
        switch (Kind) {
        case 1:
            Element = new FPoleElement;
            break;
        case 2:
            Element = new FFenceElement;
            break;
        case 4:
            Element = new FHandOverHandElement;
            break;
        case 8:
            Element = new FLedgeElement;
            break;
        case 16:
            Element = new FLadderElement;
            break;
        case 32:
            Element = new FPipeElement;
            break;
        case 64:
            Element = new FZipLineElement;
            break;
        default:
            return Ar;
        }
    } else {
        Kind = Element->GetKind();
        Ar << Kind;
    }
    Ar << Element->Flags;
    if (Ar.ArVer >= 0xaa)
        Ar << Element->unk_c;
    if (Ar.ArVer >= 0xae)
        Ar << Element->unk_10;
    Element->Serialize(Ar);
    return Ar;
}

// Scaffolding for the link, not part of the unit. The rest of the engine takes the address of the
// zero vector's pointer, which keeps the compiler from holding it in a register across stores.
void Escape(void *Address);
void Driver_GeometricElement(FArchive &Ar, FGeometricElement **Elements, INT Count)
{
    for (INT i = 0; i < Count; i++)
        Ar << Elements[i];
    Ar << Elements[Count];
    Escape(&GMath_Zero);
}
