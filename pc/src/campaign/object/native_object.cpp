// native_object.cpp -- an object that is compiled into the program, before there is a name table
#include "class.h"
#include "object_flags.h"

extern UObject *GAutoRegister;          // 0x11311ff4: the objects that wait for registration, linked by LinkerIndex

// UObject::UObject (0x3d7950): the names are kept as text and the object waits in a list until ProcessRegistrants. The
// name of the list is that of Versus.
UObject::UObject(ENativeConstructor, const TCHAR *InName, const TCHAR *InPackageName, DWORD InFlags)
    : Index(-1), HashNext(0), StateFrame(0), Linker(0), LinkerIndex(-1), Outer(0),
      ObjectFlags(InFlags | RF_Native), Name(NAME_None)
{
    *(const TCHAR **)&Outer = InPackageName;
    *(const TCHAR **)&Name = InName;
    if (!GObjInitialized) {
        *(UObject **)&LinkerIndex = GAutoRegister;
        GAutoRegister = this;
    }
}
