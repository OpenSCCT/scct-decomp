// shared_object.h -- prefix shared by reference-counting and storage helpers
#ifndef VERSUS_MAGMA_SHARED_OBJECT_H
#define VERSUS_MAGMA_SHARED_OBJECT_H

struct SharedObject {
    virtual ~SharedObject();
    unsigned references;
};

#endif
