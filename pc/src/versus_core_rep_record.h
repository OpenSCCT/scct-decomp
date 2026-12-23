// versus_core_rep_record.h -- one replicated property of a class (Versus)
#ifndef VERSUS_CORE_REP_RECORD_H
#define VERSUS_CORE_REP_RECORD_H

class UProperty;

// One element of a replicated property, as UClass::ClassReps lists it.
struct FRepRecord {
    UProperty *Property;
    INT Index;

    FRepRecord(UProperty *InProperty, INT InIndex) : Property(InProperty), Index(InIndex) {}
};

#endif
