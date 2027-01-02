// gameplay_object_pattern_info.cpp -- AEGameplayObject::HasPatternInfo
// The name is that of the virtual function of AActor.

#include "gameplay_object.h"

// Invented: what an entry of a pattern looks like. It is built and thrown away.
struct FPatternEntry {
    INT Kind;
    FString Id;

    FPatternEntry() : Kind(0) {}
};

// AEGameplayObject::HasPatternInfo (0x2eda00) -- an object has none.
UBOOL AEGameplayObject::HasPatternInfo(const FString &id)
{
    FPatternEntry Entry;
    return 0;
}
