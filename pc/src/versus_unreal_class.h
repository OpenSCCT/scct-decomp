// versus_unreal_class.h -- UClass
#ifndef VERSUS_UNREAL_CLASS_H
#define VERSUS_UNREAL_CLASS_H

#include "unreal_containers.h"
#include "versus_unreal_field.h"

// Core.Class: 0x114 bytes, 34 virtual functions
class UClass : public UState {
public:
    virtual ~UClass();

    BYTE                      unk_88[0xc];
    TArray<struct FRepRecord> ClassReps;
    TArray<class UField *>    NetFields;
    TArray<BYTE>              Defaults;
    UObject *GetDefaultObject() const { return static_cast<UObject *>(Defaults.Data); }
    BYTE                       unk_b8[0x10];
    FString                    unk_c8;
    TArray<struct FDependency> Dependencies;
    TArray<FName>              PackageImports;
    TArray<FName>              HideCategories;
    TArray<FName>              unk_f8;             // four-byte elements; names are a guess
    BYTE                       unk_104[0x10];
};

#endif // VERSUS_UNREAL_CLASS_H
