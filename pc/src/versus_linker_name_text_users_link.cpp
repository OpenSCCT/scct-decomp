// versus_linker_name_text_users_link.cpp -- ordinary callers of those string members, linked in as context for the linker constructor.
// Not a unit. The string class has another name here because the constructor expands its own copy
// of the string destructor.
#define FString FEntryString
#include "versus_string_users.cpp"
