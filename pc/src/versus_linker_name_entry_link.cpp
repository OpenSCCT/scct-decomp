// versus_linker_name_entry_link.cpp -- the serializer of a name table entry (0x3b4a0), linked in as context for the linker constructor.
// Not a unit. The string class has another name here because the constructor expands its own copy
// of the string destructor.
#define FString FEntryString
#include "versus_name_entry_serialize.cpp"
