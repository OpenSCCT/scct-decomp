// input_properties.cpp -- makes the script members of UInput from its C++ members
#include "input_properties.h"
#include "input.h"
#include "interactions.h"
#include "../core/files.h"
#include "../object/class.h"
#include "../object/property.h"
#include <stddef.h>

// VIEW: part of UStructProperty, to be joined with object/property.h: the constructor for a member
// of a C++ class.
class UNativeStructProperty : public UProperty {
public:
    UNativeStructProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags,
                          UStruct *InStruct)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags), Struct(InStruct) {}
    virtual ~UNativeStructProperty() { ConditionalDestroy(); }

    UStruct *Struct;            // the structure it holds

    DECLARE_LAZY_CLASS_IN(UNativeStructProperty, L"Core")
};

// VIEW: part of UInput, to be joined with input.h: its class object, which is made on first use
class UInputClassView : public UInput {
public:
    DECLARE_LAZY_CLASS_IN(UInputClassView, L"Engine")
};

// AddInputProperties: gives the class UInput a member for its named commands and one for the
// command of each key, so that the configuration file of the player can hold them. Then it reads
// that file. UGameEngine::Init calls it. The name is invented.
void AddInputProperties()
{
    FArchive Nowhere;

    // The structure of a named command
    UStruct *AliasStruct = new (UInputClassView::StaticClass(), L"Alias") UStruct(0);
    AliasStruct->PropertiesSize = sizeof(FInputAlias);
    new (AliasStruct, L"Alias", RF_Public)
        UNameProperty(EC_CppProperty, offsetof(FInputAlias, Alias), L"", CPF_Config);
    new (AliasStruct, L"Command", RF_Public)
        UStrProperty(EC_CppProperty, offsetof(FInputAlias, Command), L"", CPF_Config);
    AliasStruct->Link(Nowhere, 0);

    UProperty *Aliases = new (UInputClassView::StaticClass(), L"Aliases", RF_Public)
        UNativeStructProperty(EC_CppProperty, offsetof(UInput, Aliases), L"Aliases", CPF_Config,
                              AliasStruct);
    Aliases->ArrayDim = 40;

    // A key has the name of its enumerator without the IK_ in front.
    UEnum *Keys = FindObject<UEnum>(UInteractions::StaticClass(), L"EInputKey");
    for (INT i = 0; i < INPUT_KEY_COUNT; i++)
        if (Keys->Names(i) != NAME_None)
            new (UInputClassView::StaticClass(), *Keys->Names(i) + 3, RF_Public)
                UStrProperty(EC_CppProperty, offsetof(UInput, Bindings) + i * sizeof(FString),
                             L"RawKeys", CPF_Config);

    UInputClassView::StaticClass()->Link(Nowhere, 0);
    UInputClassView::StaticClass()->GetDefaultObject()->LoadConfig(1, 0, GetDefaultUserIni());
}
