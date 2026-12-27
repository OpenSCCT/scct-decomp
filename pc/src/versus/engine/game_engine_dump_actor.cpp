// game_engine_dump_actor.cpp -- writes the exported properties of an actor to a log
#include "../object/objects.h"
#include "../core/core_globals.h"
#include "../core/name_table.h"
#include "../object/field_iterator.h"
#include "../actor/actor.h"
#include "../object/property_types.h"

#define MAX_VALUE_TEXT 1024
#define ACTOR_DUMP 4                // bit of AActor::unk_2f0 that asks for the dump
#define CPF_DUMPED 0x10000          // the property flag it needs; name invented
#define RF_Suppress 0x00001000


UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);

inline UBOOL IsSuppressed(EName Event)
{
    return FName::Initialized && (FName::Names(Event)->Flags & RF_Suppress) != 0;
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
      virtual void Bind();
     virtual INT GetPropertiesSize(); virtual void CleanupDestroyed();
    virtual void Link(); virtual void Identical(); virtual void SerializeItem();
    virtual void NetSerializeItem(); virtual void ExportTextItem(); virtual void ImportText();
    virtual UBOOL ExportText(INT ArrayElement, TCHAR *ValueText, BYTE *Data, BYTE *Delta,
                             INT PortFlags) const;                      // +0x88
};

// Writes every element of one property of an actor. An object property that holds an actor is
// written by the actor's name first.
__forceinline void DumpProperty(FOutputDevice &Ar, AActor *Actor, UProperty *Property, TCHAR *Value)
{
    for (INT i = 0; i < Property->ArrayDim; i++) {
        if ((Property->PropertyFlags & CPF_DUMPED) &&
            Property->ExportText(i, Value, (BYTE *)Actor,
                                 &Actor->GetClass()->Defaults(0), 0)) {
            Log(Ar, Property->GetName());
            if (Property->ArrayDim != 1)
                Ar.Logf(L"[%i]", i);
            Log(Ar, L"=");
            if (Property->IsA(UObjectProperty::StaticClass()) &&
                ((UObjectProperty *)Property)->PropertyClass->IsChildOf(AActor::StaticClass())) {
                UObject *Object =
                    *(UObject **)((BYTE *)Actor + Property->Offset + i * Property->ElementSize);
                Ar.Logf(L"%s\r\n", Object ? Object->GetName() : L"None");
            }
            Ar.Logf(L"%s\r\n", Value);
        }
    }
}

// DumpActor (name invented): writes an actor's class, name and exported properties.
void DumpActor(FOutputDevice &Ar, AActor *Actor)
{
    if (!Actor->bTravel)
        return;
    TCHAR Value[MAX_VALUE_TEXT];
    Ar.Logf(L"Class=%s Name=%s\r\n{\r\n", Actor->GetClass()->GetPathName(0, 0),
            Actor->GetName());
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Actor->GetClass()); It; ++It)
        DumpProperty(Ar, Actor, *It, Value);
    Ar.Logf(L"}\r\n");
}

// Scaffolding for the link, not part of the unit.
void Driver_DumpActor(FOutputDevice *Ar, AActor **Actors)
{
    DumpActor(*Ar, Actors[0]);
    DumpActor(*Ar, Actors[1]);
}
