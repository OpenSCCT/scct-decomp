// profile_text.cpp -- AEPlayerController: what a player takes along, written as text and read back
// The names of the functions are invented.

#include "../../actor/level_infos.h"
#include "../../core/app_strings.h"
#include "../../core/app_text.h"
#include "../../core/output_device.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../object/field_iterator.h"
#include "../../object/property.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../mission/inventory.h"
#include "../mission/mission_manager.h"
#include "../mission/variable.h"
#include "../objects/foregrip_attach.h"
#include "../objects/launcher_attach.h"
#include "../objects/main_gun.h"
#include "../objects/shotgun_attach.h"
#include "../objects/sniper_attach.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_player_controller.h"

UBOOL ParseLine(const TCHAR **Stream, FString &Result, UBOOL Exact);     // 0x3cdaa0
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);  // 0x3cd980

// The value of a whole number that a script object has under a name, or 0.
inline INT GetScriptVariable(const TCHAR *Name, UObject *Object)
{
    UProperty *Property = FindField<UProperty>(Object->GetClass(), Name);
    return Property ? *(INT *)((BYTE *)Object + Property->Offset) : 0;
}

// SetScriptVariable (0x2cd8e0) -- sets a whole number that a script object has under a name.
void SetScriptVariable(const TCHAR *Name, UObject *Object, INT Value)
{
    UProperty *Property = FindField<UProperty>(Object->GetClass(), Name);
    if (Property)
        *(INT *)((BYTE *)Object + Property->Offset) = Value;
}

// AEPlayerController::ReadProfile (0x2ce1c0) -- reads back what WriteProfile wrote.
void AEPlayerController::ReadProfile(const TCHAR *Text)
{
    const TCHAR *Stream = Text;
    FString Line;
    while (ParseLine(&Stream, Line, 0) && Line.Len() > 0) {
        const TCHAR *Str = *Line;
        if (ParseCommand(&Str, L"HEALTH")) {
            Parse(Str, L"HEALTH=", EPawn->Health);
        } else if (ParseCommand(&Str, L"ALARM")) {
            Parse(Str, L"STAGE=", ((AEchelonLevelInfo *)Level)->AlarmStage);
        } else if (ParseCommand(&Str, L"SELECTEDITEM")) {
            FString PrimaryName;
            FString SecondaryName;
            FString PreviousName;
            if (Parse(Str, L"PRIMNAME=", PrimaryName) && Parse(Str, L"SECNAME=", SecondaryName)
                && Parse(Str, L"PREVNAME=", PreviousName)) {
                UEInventory *Inventory = EPawn->FullInventory;
                AEInventoryItem *Primary = Inventory->GetItemByClass(FName(*PrimaryName, FNAME_Find));
                AEInventoryItem *Secondary = Inventory->GetItemByClass(FName(*SecondaryName, FNAME_Find));
                AEInventoryItem *Previous = Inventory->GetItemByClass(FName(*PreviousName, FNAME_Find));
                Inventory->SetSelectedItem(Secondary);
                Inventory->SetSelectedItem(Primary);
                Inventory->PreviousEquipedItem = Previous;
            }
        } else if (ParseCommand(&Str, L"ITEM")) {
            FString Name;
            INT Num = 0;
            if (Parse(Str, L"NAME=", Name) && Parse(Str, L"NUM=", Num)) {
                UClass *ItemClass = (UClass *)StaticFindObject(
                    UClass::StaticClass(), (UObject *)-1, *Name);
                if (!ItemClass)
                    continue;
                AEInventoryItem *Item = (AEInventoryItem *)GetLevel()->SpawnActor(
                    ItemClass, NAME_None, EPawn->Location, FRotator(0, 0, 0));
                Item->Quantity = Num;
                Item->Controller = this;
                Item->SetOwner(this);
                EPawn->FullInventory->AddInventoryItem(Item);
            }
        } else if (ParseCommand(&Str, L"SHOTGUNAMMO")) {
            if (MainGun && MainGun->IsA(AEMainGun::StaticClass()) && ((AEMainGun *)MainGun)->ShotGun) {
                INT ClipAmmo = 0;
                INT ClipCapacity = 0;
                INT TotalAmmo = 0;
                if (Parse(Str, L"CLIPAMMO=", ClipAmmo) && Parse(Str, L"CLIPCAPACITY=", ClipCapacity)
                    && Parse(Str, L"TOTALAMMO=", TotalAmmo)) {
                    ((AEMainGun *)MainGun)->ShotGun->AmmoPool.ClipAmmo = ClipAmmo;
                    ((AEMainGun *)MainGun)->ShotGun->AmmoPool.ClipCapacity = ClipCapacity;
                    ((AEMainGun *)MainGun)->ShotGun->AmmoPool.TotalAmmo = TotalAmmo;
                }
            }
        } else if (ParseCommand(&Str, L"SNIPPERAMMO")) {
            if (MainGun && MainGun->IsA(AEMainGun::StaticClass()) && ((AEMainGun *)MainGun)->Sniper) {
                INT ClipAmmo = 0;
                INT ClipCapacity = 0;
                INT TotalAmmo = 0;
                if (Parse(Str, L"CLIPAMMO=", ClipAmmo) && Parse(Str, L"CLIPCAPACITY=", ClipCapacity)
                    && Parse(Str, L"TOTALAMMO=", TotalAmmo)) {
                    ((AEMainGun *)MainGun)->Sniper->AmmoPool.ClipAmmo = ClipAmmo;
                    ((AEMainGun *)MainGun)->Sniper->AmmoPool.ClipCapacity = ClipCapacity;
                    ((AEMainGun *)MainGun)->Sniper->AmmoPool.TotalAmmo = TotalAmmo;
                }
            }
        } else if (ParseCommand(&Str, L"WEAPON")) {
            FString Name;
            INT Ammo = 0;
            INT ClipAmmo = 0;
            if (Parse(Str, L"NAME=", Name) && Parse(Str, L"AMMO=", Ammo) && Parse(Str, L"CLIPAMMO=", ClipAmmo)) {
                UClass *WeaponClass = (UClass *)StaticFindObject(
                    UClass::StaticClass(), (UObject *)-1, *Name);
                if (!WeaponClass)
                    continue;
                AEWeapon *&Weapon = WeaponClass->IsChildOf(AETwoHandedWeapon::StaticClass()) ? MainGun : HandGun;
                if (!Weapon)
                    Weapon = (AEWeapon *)GetLevel()->SpawnActor(
                        WeaponClass, NAME_None, EPawn->Location, FRotator(0, 0, 0));
                if (!ActiveGun)
                    ActiveGun = Weapon;
                Weapon->Controller = this;
                Weapon->SetOwner(this);
                Weapon->Instigator = EPawn;
                Weapon->AmmoPool.TotalAmmo = Ammo;
                Weapon->AmmoPool.ClipAmmo = ClipAmmo;
                EPawn->FullInventory->AddInventoryItem(Weapon);
                eventAttachObject(Weapon, Weapon->AttachAwayTag, -1, 0, NAME_None, NAME_None, NAME_None,
                    GDefaultVector, FRotator(0, 0, 0));
                if (Weapon->IsA(AEMainGun::StaticClass())) {
                    AEMainGun *Gun = (AEMainGun *)Weapon;
                    Gun->DestroyAttachment(1, 1, 1, 1);
                    UBOOL bForegrip = 0;
                    UBOOL bLauncher = 0;
                    UBOOL bSniper = 0;
                    UBOOL bShotgun = 0;
                    ParseUBOOL(Str, L"ATTACH1=", bForegrip);
                    ParseUBOOL(Str, L"ATTACH2=", bLauncher);
                    ParseUBOOL(Str, L"ATTACH3=", bSniper);
                    ParseUBOOL(Str, L"ATTACH4=", bShotgun);
                    Gun->CreateAttachment(bForegrip, bLauncher, bSniper, bShotgun);
                    FString Active;
                    if (Gun->ActiveAttach && Parse(Str, L"ACTIVEATTACH=", Active)
                        && !appStristr(Gun->ActiveAttach->GetClass()->GetName(), *Active))
                        Gun->SwitchAttachment();
                }
            }
        } else if (ParseCommand(&Str, L"GAMEVAR")) {
            AEchelonGameInfo *Game = (AEchelonGameInfo *)Level->Game;
            INT GameVar1 = 0;
            INT GameVar2 = 0;
            INT GameVar3 = 0;
            INT GameVar4 = 0;
            if (Game && Game->VarObject && Parse(Str, L"GAMEVAR1=", GameVar1) && Parse(Str, L"GAMEVAR2=", GameVar2)
                && Parse(Str, L"GAMEVAR3=", GameVar3) && Parse(Str, L"GAMEVAR4=", GameVar4)) {
                SetScriptVariable(L"GameVar1", Game->VarObject, GameVar1);
                SetScriptVariable(L"GameVar2", Game->VarObject, GameVar2);
                SetScriptVariable(L"GameVar3", Game->VarObject, GameVar3);
                SetScriptVariable(L"GameVar4", Game->VarObject, GameVar4);
            }
        } else if (ParseCommand(&Str, L"STAT")) {
            INT Type = 0;
            INT Num = 0;
            if (MISSION && Parse(Str, L"TYPE=", Type) && Parse(Str, L"num=", Num)) {
                for (INT i = 0; i < Num; i++)
                    MISSION->AddStats((eMMStatAction)Type, 0);
            }
        } else if (ParseCommand(&Str, L"PREVMAPTIME")) {
            FLOAT Time = 0.0f;
            if (MISSION && Parse(Str, L"TIME=", Time))
                MISSION->prevMapTime = Time;
        }
    }
}
