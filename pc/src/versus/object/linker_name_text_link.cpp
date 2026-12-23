// linker_name_text_link.cpp -- the string members that serializer calls, linked in as context for
// the linker constructor. Not a unit. The string class has another name here because the
// constructor expands its own copy of the string destructor.
#define FString FEntryString
#include "../core/fstring_link.cpp"
