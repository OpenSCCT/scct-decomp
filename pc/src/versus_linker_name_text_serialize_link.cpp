// versus_linker_name_text_serialize_link.cpp -- the string serializer the name entry one calls, linked in as context for the linker constructor.
// Not a unit. The string class has another name here because the constructor expands its own copy
// of the string destructor.
#define FString FEntryString
#include "versus_fstring_serialize.cpp"
