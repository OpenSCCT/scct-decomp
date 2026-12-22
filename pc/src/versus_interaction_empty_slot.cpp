// versus_interaction_empty_slot.cpp -- a virtual function of UInteraction with an empty body
#include "versus_texture_layout.h"

class FString : public TArray<TCHAR> {
public:
    FString(const FString &Other);
    ~FString();                         // 0x48b0
};

class UInteraction : public UObject {
public:
    // Takes a string by value and one more word. What it is for is unknown.
    virtual void VirtualSlot22(FString Text, DWORD Param);
};

// UInteraction's slot 22 (vtable 0x10c0b468)
void UInteraction::VirtualSlot22(FString Text, DWORD Param)
{
}
