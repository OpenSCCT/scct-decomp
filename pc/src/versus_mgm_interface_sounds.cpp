// versus_mgm_interface_sounds.cpp -- the sounds that the Magma menus ask for by number
//
// The handler's class name is a placeholder: it is known by its vtable and by the constructor of
// the Magma menu system, which registers it. The engine members carry their script names.
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

#define NULL 0

struct FVector {
    FLOAT X, Y, Z;

    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

enum EName { NAME_InitSounds = 0xe344e };

class FName {
public:
    FName(EName N) : Index(N) {}

private:
    INT Index;
};

class UFunction;

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = NULL);

    UFunction *FindFunctionChecked(FName InName, INT Global = 0);

    BYTE unk_4[0x28 - 0x4];
};

class USound;
class AActor;
class APlayerController;

class UPersistentData : public UObject {
public:
    void eventInitSounds() { ProcessEvent(FindFunctionChecked(NAME_InitSounds), NULL); }

    BYTE unk_28[0x60 - 0x28];
    USound *SND_Navigation;       // 0x60
    USound *SND_Validation;       // 0x64
    USound *SND_DisplayCharacter; // 0x68
    USound *SND_OpenPage;         // 0x6c
    USound *SND_Flash;            // 0x70
    USound *SND_Bip;              // 0x74
    USound *SND_Scan;             // 0x78
};

class UViewport {
public:
    BYTE unk_0[0x30];
    APlayerController *Actor; // 0x30
};

class UAudioSubsystem {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                            FLOAT Volume, FLOAT Radius, FLOAT Pitch, INT Flags,
                            FLOAT FadeDuration, FLOAT Priority, INT Bone); // 0x70
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual UViewport *GetViewport(); // 0xc4

};

// The sound slot and flag of menu sounds. The names are invented.
enum { SLOT_Interface = 6, SF_16 = 0x10 };

class UEngine {
public:
    BYTE unk_0[0x34];
    UAudioSubsystem *Audio; // 0x34
};

class ULevel {
public:
    BYTE unk_0[0xf0];
    UEngine *Engine; // 0xf0
};

class UGameEngine {
public:
    BYTE unk_0[0x130];
    ULevel *GLevel;                  // 0x130
    BYTE unk_134[0x184 - 0x134];
    UPersistentData *GPersistentData; // 0x184
};

struct MgmMenuSystem {
    BYTE unk_0[0x34];
    UGameEngine *Engine; // 0x34
};
extern MgmMenuSystem *GMgmMenuSystem;

// The number a menu hands over for each sound.
enum EMgmSound {
    MGMSND_Navigation = 0,
    MGMSND_Validation = 1,
    MGMSND_Validation2 = 2,
    MGMSND_OpenPage = 3,
    MGMSND_Bip = 4,
    MGMSND_Flash = 5,
    MGMSND_Scan = 6
};

// Vtable slot 2 of the handler that the menu system registers last.
class FMagmaHandlerF_14c100 {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void PlaySound(INT Sound);
};

// FMagmaHandlerF_14c100::PlaySound
void FMagmaHandlerF_14c100::PlaySound(INT Sound)
{
    UGameEngine *Engine = GMgmMenuSystem->Engine;
    UAudioSubsystem *Audio = Engine->GLevel->Engine->Audio;
    UPersistentData *PersistentData = Engine->GPersistentData;
    if (!PersistentData->SND_Navigation)
        PersistentData->eventInitSounds();
    if (Audio && Audio->GetViewport() && Audio->GetViewport()->Actor) {
        switch (Sound) {
        case MGMSND_Navigation:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Navigation, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Validation:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Validation, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Validation2:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Validation, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_OpenPage:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_OpenPage, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Bip:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Bip, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Flash:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Flash, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        case MGMSND_Scan:
            Audio->PlaySound(NULL, SLOT_Interface, PersistentData->SND_Scan, FVector(0.f, 0.f, 0.f),
                             1.f, 100.f, 1.f, SF_16, 0.f, 0.f, -1);
            break;
        }
    }
}
