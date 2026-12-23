// versus_property_size_archive.h -- the archive that measures how many bytes a property would take
#ifndef VERSUS_PROPERTY_SIZE_ARCHIVE_H
#define VERSUS_PROPERTY_SIZE_ARCHIVE_H

#include "versus_object_archive.h"
#include "versus_core_archive.h"

// Counts what is written and keeps none of it. The class name is ours.
class FArchivePropertySize : public FArchive {
public:
    void Serialize(void *Data, INT Num);
    FArchive &operator<<(UObject *&Object);
    FArchive &operator<<(FName &Name);

private:
    INT Size;
    FArchive *Saver;                    // the archive whose name and object indices are used
};

#endif // VERSUS_PROPERTY_SIZE_ARCHIVE_H
