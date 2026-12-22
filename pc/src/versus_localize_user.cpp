// versus_localize_user.cpp -- an ordinary caller of Localize, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold the function to the
// ordinary convention when everything else is generated at link time.

typedef unsigned short TCHAR;
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package);

const TCHAR *UseLocalize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package)
{
    return Localize(Section, Key, Package);
}
