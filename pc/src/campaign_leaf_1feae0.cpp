// The caller passes each field address in ECX. These three fastcall entry points forward to the
// already matched AActor slot-27 stub at VA 0x10d9d570. Function and parameter names invented.
extern "C" void __fastcall AActor_slot_27_r02afd0(void* self);

void __fastcall Unk_10afeae0(void* self)
{
    AActor_slot_27_r02afd0(self);
}

void __fastcall Unk_10aff4b0(void* self)
{
    AActor_slot_27_r02afd0(self);
}

void __fastcall Unk_10aff980(void* self)
{
    AActor_slot_27_r02afd0(self);
}
