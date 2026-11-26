// campaign_leaf_21ee00.cpp -- free function at VA 0x10b1ee00. It returns the second stack
// argument and ignores the first. Its caller at VA 0x10b16f29 passes 0x30 and the pointer returned
// by the function at VA 0x10d02280, then tests the returned pointer. The function and parameter
// names are invented; the addresses and behavior come from the binary.

// Unk_10b1ee00
void* Unk_10b1ee00(unsigned int Unk0, void* Value)
{
    return Value;
}
