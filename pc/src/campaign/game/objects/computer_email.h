// computer_email.h -- UComputerEmail
#ifndef CAMPAIGN_GAME_OBJECTS_COMPUTER_EMAIL_H
#define CAMPAIGN_GAME_OBJECTS_COMPUTER_EMAIL_H

#include "computer_access_component.h"

class AEPlayerController;

// EchelonIngredient.ComputerEmail: 0xa4 bytes, 28 virtual functions
class UComputerEmail : public UComputerAccessComponent {
public:
    FStringNoInit EmailFrom;
    FStringNoInit EmailTo;
    FStringNoInit EmailDate;
    FStringNoInit EmailSubject;
    FStringNoInit EmailBody;
    DWORD bLocalized : 1;

    virtual ~UComputerEmail() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void SetLocalization();
    virtual UBOOL Access(AEPlayerController *epc);

    DECLARE_LAZY_CLASS_IN(UComputerEmail, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_COMPUTER_EMAIL_H
