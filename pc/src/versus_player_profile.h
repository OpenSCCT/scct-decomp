#ifndef VERSUS_PLAYER_PROFILE_H
#define VERSUS_PLAYER_PROFILE_H

class ASPlayerController;

// SBase.SPlayerProfile: 0xe4 bytes, 22 virtual functions
class USPlayerProfile : public UObject {
public:
    virtual ~USPlayerProfile();
    FString eventGetIcoGadgetInCurrentTeam(INT Index, ASPlayerController *Controller);

    BYTE            unk_28[0x2c];
    FString         unk_54;
    FString         unk_60;
    FString         unk_6c;
    BYTE            unk_78[0x60];
    TArray<FString> unk_d8;
};

#endif
