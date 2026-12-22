// versus_menu_manager_pages_users.cpp -- an ordinary caller of operator delete, as context
//
// Compiled without /GL. The user interface library, which is not link-time compiled, releases its
// objects through the same operator delete, so the exception clean-up of
// versus_menu_manager_pages.cpp passes the pointer on the stack. Frozen: that unit depends on it.

// Scaffolding for the link, not part of any unit.
void ReleaseScreen(void *Screen) { operator delete(Screen); }
