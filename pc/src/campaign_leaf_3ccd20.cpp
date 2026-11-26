// campaign_leaf_3ccd20.cpp -- returns its first pointer argument unchanged. Ghidra records calls
// to the functions at 0x10cccd20 and 0x10cccdd0; their owning type and role remain unknown.

extern "C" void* __cdecl Unk_10cccd20(void* Value)
{
    return Value;
}
