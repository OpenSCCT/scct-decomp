// computer_localization.cpp -- what a computer offers: the texts come from the language file of the map
#include "../../actor/actor.h"
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "computer_email.h"

// Takes the folder and the ending off the name of a map (0x13f2b0). The name is invented.
FString RemoveMapExtension(FString Map);

// UComputerAccessComponent::SetLocalization: the virtual function in slot 24. Looks up the name and the kind.
void UComputerAccessComponent::SetLocalization()
{
    FString Package = FString::Printf(L"Localization\\%s", *RemoveMapExtension(Owner->XLevel->URL.Map));
    AccessName = Localize(L"Computer", *AccessName, *Package, 0, 0, 1);
    static FString TypeObjective(L"TypeObjective");
    if (eObjective)
        CompType = TypeObjective;
    CompType = Localize(L"Computer", *CompType, L"Localization\\HUD", 0, 0, 1);
}

// UComputerEmail::SetLocalization: overrides the virtual function in slot 24. Looks up the parts of the letter, once.
void UComputerEmail::SetLocalization()
{
    if (!bLocalized) {
        UComputerAccessComponent::SetLocalization();
        bLocalized = 1;
        FString Package = FString::Printf(L"Localization\\%s", *RemoveMapExtension(Owner->XLevel->URL.Map));
        EmailFrom = Localize(L"Email", *EmailFrom, *Package, 0, 0, 1);
        EmailTo = Localize(L"Email", *EmailTo, *Package, 0, 0, 1);
        EmailDate = Localize(L"Email", *EmailDate, *Package, 0, 0, 1);
        EmailSubject = Localize(L"Email", *EmailSubject, *Package, 0, 0, 1);
        EmailBody = Localize(L"Email", *EmailBody, *Package, 0, 0, 1);
        AccessName = EmailSubject;
    }
}
