// campaign_leaf_4bd420.cpp -- free function at VA 0x10dbd420: calls the method at VA 0x10961930
// of the global object at VA 0x1131b110 with 5 and the result of the free function at
// VA 0x10d98f30. All names are invented.

#include "campaign_global_1131b110.h"

unsigned int Unk_10d98f30();

// Unk_10dbd420
void Unk_10dbd420()
{
    GUnk_1131b110.Unk_10961930(5, Unk_10d98f30());
}
