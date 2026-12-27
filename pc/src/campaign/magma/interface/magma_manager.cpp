// magma_manager.cpp -- the manager that joins the Magma library to the engine
//
// The names are invented.
#define MAGMA_WITH_EXCEPTIONS

#include "../../core/app_strings.h"
#include "../../core/app_text.h"
#include "../../core/compiled_out_check.h"
#include "../../core/fstring_inline.h"
#include "../../actor/controllers.h"
#include "../../engine/client.h"
#include "../../engine/engine.h"
#include "../../engine/viewport.h"
#include "magma_manager.h"
#include "../interpolation.h"
#include "../markup_reader.h"
#include "../binary_reader.h"
#include "../render_state.h"
#include "pixmap_font_unreal.h"
#include "unreal_objects.h"

CMagmaManager *NewMagmaManager();                   // 0x212dd0

// HostUnreal::CreateFileAccess
magma::FileAccess *magma::HostUnreal::CreateFileAccess()
{
    return new FileUnreal;
}

// HostUnreal::HostSlot2
void *magma::HostUnreal::HostSlot2()
{
    return 0;
}

// CreateMagmaManager
void CreateMagmaManager()
{
    magma::SetMenuSystem(NewMagmaManager());
    bMagmaManagerExists = true;
}

// DestroyMagmaManager
void DestroyMagmaManager()
{
    if (bMagmaManagerExists)
        magma::DestroyMenuSystem();
    bMagmaManagerExists = false;
}

// GetMagmaManager
CMagmaManager *GetMagmaManager()
{
    if (!bMagmaManagerExists)
        CreateMagmaManager();
    return static_cast<CMagmaManager *>(magma::menuSystem);
}

// CMagmaManager::SetViewport
bool CMagmaManager::SetViewport(UViewport *InViewport)
{
    if (Engine && Engine->Client && InViewport) {
        Viewport = InViewport;
        return true;
    }
    return false;
}

// CMagmaManager::GetScreenSize
bool CMagmaManager::GetScreenSize(int &Width, int &Height)
{
    Width = magma::renderState->canvasWidth;
    Height = magma::renderState->canvasHeight;
    return true;
}

// CMagmaManager::CreateInterpolator
void CMagmaManager::CreateInterpolator()
{
    magma::interpolator = new magma::Interpolator;
}

// CMagmaManager::FindPlayer
CMagmaPlayer *CMagmaManager::FindPlayer(INT Player) const
{
    for (INT i = 0; i < Players.Num(); i++) {
        CMagmaPlayer *Owner = Players(i);
        if (Owner && Owner->GetPlayer() == Player)
            return Owner;
    }
    return 0;
}

// CMagmaManager::GetPageStack
magma::PageStack *CMagmaManager::GetPageStack(INT Player) const
{
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (!Owner)
        return 0;
    return Owner->GetPageStack();
}

// CMagmaManager::GetViewport
UViewport *CMagmaManager::GetViewport() const
{
    if (!Engine)
        return 0;
    if (Viewport)
        return Viewport;
    return Engine->Client->Viewports(0);
}

// CMagmaManager::DestroyInterpolator
void CMagmaManager::DestroyInterpolator()
{
    delete magma::interpolator;
    magma::interpolator = 0;
}

// CMagmaManager::GetPageStack
magma::PageStack *CMagmaManager::GetPageStack()
{
    return GetPageStack(GetCurrentPlayer());
}

// CMagmaManager::FindPackage
magma::Package *CMagmaManager::FindPackage(const char *Name, INT Player) const
{
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (!Owner)
        return 0;
    return Owner->FindPackage(Name);
}

// CMagmaPlayer::GetPackages
bool CMagmaPlayer::GetPackages(TArray<magma::Package *> &Result) const
{
    for (magma::PackageList::const_iterator It = Packages.begin(); It != Packages.end(); ++It)
        Result.AddItem(*It);
    return true;
}

// CMagmaManager::CMagmaManager
CMagmaManager::CMagmaManager() : Engine(0), Viewport(0)
{
    magma::StreamFactory *Streams = new magma::StreamFactoryUnreal;
    magma::ActionFactory *Actions = new magma::ActionFactoryUnreal;
    magma::ReaderFactory *Readers = new magma::ReaderFactoryUnreal;
    magma::ContentFactory *Contents = new magma::ContentFactoryUnreal;
    magma::CreateObjectFactory(Contents, Readers, Actions, Streams);
    CreateInterpolator();
    magma::SetHost(new magma::HostUnreal);
    magma::CreateFontManager(new magma::FontFactoryUnreal);
}

// CMagmaManager::~CMagmaManager
CMagmaManager::~CMagmaManager()
{
    for (INT i = 0; i < Players.Num(); i++)
        delete Players(i);
    Players.Empty();
    DestroyInterpolator();
    magma::DestroyHost();
    magma::DestroyFontManager();
    magma::DestroyObjectFactory();
}

// CMagmaManager::RemovePlayer
bool CMagmaManager::RemovePlayer(INT Player)
{
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (Owner) {
        delete Owner;
        Players.RemoveItem(Owner);
        return true;
    }
    return false;
}

// CMagmaManager::UnloadPackage: a player without packages is removed as well
bool CMagmaManager::UnloadPackage(INT Player, magma::Package *Package)
{
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (!Owner)
        return false;
    FString Name(Package ? appFromAnsi(Package->name.c_str()) : L"");
    if (Package) {
        Owner->Packages.remove(Package);
        delete Package;
    }
    if (Owner->GetPackageCount() == 0)
        RemovePlayer(Player);
    return true;
}

// CMagmaManager::UnloadPackage
bool CMagmaManager::UnloadPackage(INT Player, const char *Name)
{
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (!Owner)
        return false;
    return UnloadPackage(Player, Owner->FindPackage(Name));
}

// CMagmaManager::UnloadPackages: the last one first
bool CMagmaManager::UnloadPackages(INT Player)
{
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (!Owner)
        return false;
    TArray<magma::Package *> Packages;
    Owner->GetPackages(Packages);
    for (INT i = Packages.Num() - 1; i >= 0; i--)
        UnloadPackage(Player, Packages(i));
    Packages.Empty();
    return true;
}

// CMagmaManager::Serialize: keeps the objects of the engine that the packages use
bool CMagmaManager::Serialize(FArchive &Ar, INT Player)
{
    TArray<magma::Package *> Packages;
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (Owner)
        Owner->GetPackages(Packages);
    for (INT i = 0; i < Packages.Num(); i++) {
        magma::PackageUnreal *Package = static_cast<magma::PackageUnreal *>(Packages(i));
        Package->Serialize(Ar);
        for (DWORD Material = 0; Material < Package->materials.size(); Material++)
            static_cast<magma::MaterialUnreal *>(Package->materials[Material])->Serialize(Ar);
        for (DWORD Font = 0; Font < Package->fonts.size(); Font++)
            static_cast<magma::PixmapFontUnreal *>(&*Package->fonts[Font])->Serialize(Ar);
    }
    Packages.Empty();
    return true;
}

// CMagmaPlayer::CMagmaPlayer
CMagmaPlayer::CMagmaPlayer(UViewport *InViewport, INT InPlayer) : Viewport(InViewport),
    Player(InPlayer)
{
    Pages = new magma::PageStack(true, true);
}

// CMagmaManager::AddPlayer
bool CMagmaManager::AddPlayer(UViewport *InViewport, INT Player)
{
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (!Owner) {
        Owner = new CMagmaPlayer(InViewport, Player);
        if (Owner) {
            Players.AddItem(Owner);
            return true;
        }
    }
    return false;
}

// CMagmaPlayer::DeletePackages
void CMagmaPlayer::DeletePackages()
{
    for (magma::PackageList::iterator It = Packages.begin(); It != Packages.end(); ++It)
        delete *It;
    Packages.clear();
}

// CMagmaManager::LoadPackage: text files end in .mgm, all others are binary
magma::Package *CMagmaManager::LoadPackage(INT Player, const char *Directory, const char *FileName)
{
    CMagmaPlayer *Owner = FindPlayer(Player);
    if (!Owner)
        return 0;
    if (Owner->FindPackage(FileName))
        return Owner->FindPackage(FileName);
    magma::Package *Package = new magma::PackageUnreal(FileName);
    if (!Package)
        return 0;
    FString Path(appFromAnsi(FileName));
    FString Extension = Path.Right(4);
    if (Extension == L".mgm") {
        magma::MarkupReader *Reader =
            magma::GetObjectFactory()->CreateMarkupReader(Package, Directory, Owner->Packages);
        if (!Reader)
            return 0;
        if (!Reader->Load(appToAnsi(*Path))) {
            delete Reader;
            return 0;
        }
        Package->Accept(*Reader);
        delete Reader;
    } else {
        magma::BinaryReader *Reader =
            magma::GetObjectFactory()->CreateBinaryReader(Package, Directory, Owner->Packages);
        if (!Reader)
            return 0;
        if (!Reader->Load(appToAnsi(*Path))) {
            delete Reader;
            return 0;
        }
        Package->Accept(*Reader);
        Reader->Close();
        delete Reader;
    }
    Owner->Packages.push_back(Package);
    return Package;
}
