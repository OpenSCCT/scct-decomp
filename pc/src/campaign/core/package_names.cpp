// package_names.cpp -- telling the files of packages from others
#include "app_text.h"
#include "containers.h"
#include "fstring_inline.h"

// appIsPackageName (0x3ca870): whether a file name ends in the extension of the platform's packages. The name is invented.
bool appIsPackageName(const TCHAR *Filename)
{
    const TCHAR *Extension = appPackageExtension();
    UBOOL bPackage = FString(Filename).Right(appStrlen(Extension)) == Extension;
    return bPackage ? true : false;
}
