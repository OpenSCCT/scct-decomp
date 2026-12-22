// versus_linker_entries_link.cpp -- the serializers of the import and export tables' entries
// (0x57950 and 0x57a00), linked in as context for the linker constructor. Not a unit: the
// recorded source under the linker's type names.
#define FCompactIndex FLinkerCompactIndex
#define UnnamedStruct_57950 FObjectExport
#define UnnamedStruct_57a00 FObjectImport

class FArchive;
struct FObjectImport;
struct FObjectExport;
// noinline stands for the callers this link does not have.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FObjectImport &Import);
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FObjectExport &Export);

#include "versus_vd4_item_0235.cpp"
