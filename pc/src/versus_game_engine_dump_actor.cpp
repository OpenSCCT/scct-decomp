// versus_game_engine_dump_actor.cpp -- writes the exported properties of an actor to a log
#include "versus_core_objects.h"

#define MAX_VALUE_TEXT 1024
#define ACTOR_DUMP 4                // bit of AActor::unk_2f0 that asks for the dump
#define CPF_DUMPED 0x10000          // the property flag it needs; name invented
#define NAME_Log ((EName)0x24c)
#define RF_Suppress 0x00001000

extern TCHAR GCmdLine[];
extern UBOOL FName_Initialized;
extern const TCHAR ObjectNameFormat[];      // L"%s\r\n", retail keeps a second copy of it

UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);

inline UBOOL IsSuppressed(EName Event)
{
    return FName_Initialized && (FName_Names(Event)->Flags & RF_Suppress) != 0;
}

// FOutputDevice::Log
inline void Log(FOutputDevice &Ar, const TCHAR *Text)
{
    if (!IsSuppressed(NAME_Log))
        Ar.Serialize(Text, NAME_Log);
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Ar.Flush();
}

class UPropertyBase : public UField {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual UBOOL ExportText(INT ArrayElement, TCHAR *ValueText, BYTE *Data, BYTE *Delta,
                             INT PortFlags) const;                      // +0x88
};

class UProperty : public UPropertyBase {
public:
    SWORD ArrayDim;                 // +0x30
    SWORD ElementSize;              // +0x32
    DWORD PropertyFlags;            // +0x34
    BYTE  unk_38[0x4];
    INT   Offset;                   // +0x3c
    BYTE  unk_40[0x58 - 0x40];
};

class UObjectProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UClass *PropertyClass;          // +0x58
};

class UActorClass : public UClass {
public:
    BYTE         unk_8c[0xac - 0x8c];
    TArray<BYTE> Defaults;          // +0xac
};

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE  unk_28[0x2f0 - 0x28];
    DWORD unk_2f0;                  // +0x2f0
};

template <class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() { return (T *)Field; }
    T *operator->() { return (T *)Field; }
    void IterateToNext();

protected:
    UStruct *Struct;
    UField  *Field;
};

// Writes every element of one property of an actor. An object property that holds an actor is
// written by the actor's name first.
__forceinline void DumpProperty(FOutputDevice &Ar, AActor *Actor, UProperty *Property, TCHAR *Value)
{
    for (INT i = 0; i < Property->ArrayDim; i++) {
        if ((Property->PropertyFlags & CPF_DUMPED) &&
            Property->ExportText(i, Value, (BYTE *)Actor,
                                 &((UActorClass *)Actor->GetClass())->Defaults(0), 0)) {
            Log(Ar, Property->GetName());
            if (Property->ArrayDim != 1)
                Ar.Logf(L"[%i]", i);
            Log(Ar, L"=");
            if (Property->IsA(UObjectProperty::StaticClass()) &&
                ((UObjectProperty *)Property)->PropertyClass->IsChildOf(AActor::StaticClass())) {
                UObject *Object =
                    *(UObject **)((BYTE *)Actor + Property->Offset + i * Property->ElementSize);
                Ar.Logf(ObjectNameFormat, Object ? Object->GetName() : L"None");
            }
            Ar.Logf(L"%s\r\n", Value);
        }
    }
}

// DumpActor (name invented): writes an actor's class, name and exported properties.
void DumpActor(FOutputDevice &Ar, AActor *Actor)
{
    if (!(Actor->unk_2f0 & ACTOR_DUMP))
        return;
    TCHAR Value[MAX_VALUE_TEXT];
    Ar.Logf(L"Class=%s Name=%s\r\n{\r\n", Actor->GetClass()->GetPathName(0, 0),
            Actor->GetName());
    for (TFieldIterator<UProperty> It(Actor->GetClass()); It; ++It)
        DumpProperty(Ar, Actor, *It, Value);
    Ar.Logf(L"}\r\n");
}

// Scaffolding for the link, not part of the unit.
void Driver_DumpActor(FOutputDevice *Ar, AActor **Actors)
{
    DumpActor(*Ar, Actors[0]);
    DumpActor(*Ar, Actors[1]);
}
