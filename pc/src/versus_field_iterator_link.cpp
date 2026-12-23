// versus_field_iterator_link.cpp -- the property iterator's step, linked in as context
//
// Its callers pass `this` in esi, as link-time code generation chose. The function is a unit of
// versus_struct_property_fields.cpp; noinline stands for the callers this link does not have.
#include "versus_core_class.h"

// TFieldIterator<UProperty, CLASS_IsAUProperty>::IterateToNext
template <class T, DWORD ClassFlag>
__declspec(noinline) void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->Class->ClassFlags & ClassFlag)
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}
template void TFieldIterator<UProperty, CLASS_IsAUProperty>::IterateToNext();
