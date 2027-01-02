// kept_variable_list.cpp -- finds the variables of the player that the game keeps from one map to the next
#include "../core/fstring_inline.h"
#include "../core/fstring_split_into.h"
#include "../object/field_iterator.h"
#include "../object/property.h"
#include "../game/mission/variable.h"
#include "game_flow_screens.h"
#include "game_info_class.h"

// VIEW: part of FString, to be joined with core/containers.h
class FOrderedString : public FString {
public:
    UBOOL operator<=(const TCHAR *Other) const;
    UBOOL operator>=(const TCHAR *Other) const;
};

// FString::operator<=: whether the text comes before another one or is equal to it. The name follows from the work.
inline UBOOL FOrderedString::operator<=(const TCHAR *Other) const
{
    return appStricmp(**this, Other) <= 0;
}

// FString::operator>=: whether the text comes behind another one or is equal to it. The name follows from the work.
inline UBOOL FOrderedString::operator>=(const TCHAR *Other) const
{
    return appStricmp(**this, Other) >= 0;
}

// Whether the text is one digit.
#define IS_DIGIT(Text) (((const FOrderedString &)(Text)) >= L"0" && ((const FOrderedString &)(Text)) <= L"9")

// The name of a property. The original has the body of UObject::GetName in line here.
inline const TCHAR *GetPropertyName(const UProperty *Property)
{
    return *Property->Name;
}

// CollectKeptVariables: lists the variables of a class whose names start with g and two digits. Returns how many it
// found. The name is invented.
INT CollectKeptVariables(UStruct *Class, UObject *Owner, TArray<FKeptVariable> *Values)
{
    Values->Reset();
    for (TFieldIterator<UProperty> It(Class); It; ++It) {
        for (INT i = 0; i < It->ArrayDim; i++) {
            FString Name(GetPropertyName(*It));
            // The order of calls and inline bodies in the executable asks for two tests that leave no code here.
            if (Values && It) {
                if (Name.Left(1) == L"g") {
                    if (IS_DIGIT(Name.Mid(1, 1))) {
                        if (IS_DIGIT(Name.Mid(2, 1))) {
                            FKeptVariable Variable;
                            Variable.Property = *It;
                            Variable.Value = 0;
                            Values->AddItem(Variable);
                        }
                    }
                }
            }
        }
    }
    return Values->Num();
}
