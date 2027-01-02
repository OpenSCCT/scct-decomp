// object_serialize.cpp -- what every object stores
#include "../script/script_frame.h"
#include "class.h"
#include "linker.h"
#include "object_flags.h"

// UObject::HashObject, in line here as well as a function of its own (0x3d6fc0)
// VIEW: part of UObject, to be joined with object.h
inline void UObject::HashObject()
{
    INT Hash = Name.GetIndex() & 4095;
    HashNext = GObjHash[Hash];
    GObjHash[Hash] = this;
}

// UObject::Serialize (0x3d9030): the name and the owner when the archive is no file, the script state and the
// properties. A package keeps the name and the owner in its table of exports.
void UObject::Serialize(FArchive &Ar)
{
    SetFlags(RF_DebugSerialize);
    if (Class != UClass::StaticClass())
        Ar.Preload(Class);
    if ((!Ar.IsLoading() && !Ar.IsSaving()) || Ar.IsTrans()) {
        FName LoadName = Name;
        UObject *LoadOuter = Outer;
        Ar << LoadName << LoadOuter << *(UObject **)&Class;
        if (Ar.IsLoading()) {
            if (LoadName != Name || LoadOuter != Outer) {
                if (Outer || Name != NAME_None)
                    UnhashObject(Outer ? Outer->GetIndex() : 0);
                Name = LoadName;
                Outer = LoadOuter;
                HashObject();
            }
        }
    }
    if (!Ar.IsLoading() && !Ar.IsSaving())
        Ar << *(UObject **)&Linker;
    if (!Ar.IsTrans()) {
        if (GetFlags() & RF_HasStack) {
            if (!StateFrame)
                StateFrame = new(L"ObjectStateFrame") FStateFrame(this);
            Ar << StateFrame->Node << StateFrame->StateNode;
            Ar << StateFrame->ProbeMask;
            Ar << StateFrame->LatentAction;
            if (StateFrame->Node) {
                Ar.Preload(StateFrame->Node);
                INT Offset = StateFrame->Code ? StateFrame->Code - &StateFrame->Node->Script(0) : -1;
                Ar << *(FCompactIndex *)&Offset;
                StateFrame->Code = Offset != -1 ? &StateFrame->Node->Script(Offset) : 0;
            } else {
                StateFrame->Code = 0;
            }
        } else if (StateFrame) {
            delete StateFrame;
            StateFrame = 0;
        }
    }
    if (Class != UClass::StaticClass()) {
        if ((Ar.IsLoading() || Ar.IsSaving()) && !Ar.IsTrans())
            Class->SerializeTaggedProperties(Ar, (BYTE *)this, Class);
        else
            Class->SerializeBin(Ar, (BYTE *)this, 0);
    }
    INT Size = Class->GetPropertiesSize();
    Ar.CountBytes(Size, Size);
}
