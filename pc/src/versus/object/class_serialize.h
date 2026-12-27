// class_serialize.h -- what UClass::Serialize reads and calls
#ifndef VERSUS_OBJECT_CLASS_SERIALIZE_H
#define VERSUS_OBJECT_CLASS_SERIALIZE_H

#include "../core/array_storage.h"
#include "../core/app_memzero.h"
#include "../core/guid.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "object.h"
#include "../core/containers.h"
#include "../core/array_clear.h"
#include "../core/array_count.h"
#include "../core/qword.h"
#include "uclass.h"
#include "uclass_defaults.h"

enum { INDEX_NONE = -1 };

// UObject::ObjectFlags bits that a class of an old package gets.
enum { ObjectFlags_80004 = 0x80004 };

inline FArchive &operator<<(FArchive &Ar, FGuid &Guid)
{
    return Ar << Guid.A << Guid.B << Guid.C << Guid.D;
}

FArchive &operator<<(FArchive &Ar, TArray<FDependency> &Array);     // RVA 0x3e260
FArchive &operator<<(FArchive &Ar, TArray<FName> &Array);           // RVA 0x1fd80

class UField;
class UProperty;

#endif
