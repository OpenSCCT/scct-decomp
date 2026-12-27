// magma_manager.h -- the manager that joins the Magma library to the engine
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_INTERFACE_MAGMA_MANAGER_H
#define CAMPAIGN_MAGMA_INTERFACE_MAGMA_MANAGER_H

#include "../../core/containers.h"
#include "../manager.h"
#include "../page_stack.h"

class FArchive;
class UEngine;
class UViewport;

// What one player has open. Vtable at VA 0x110db3f8.
class CMagmaPlayer {
public:
    DECLARE_MAGMA_ALLOCATION

    CMagmaPlayer(UViewport *InViewport, INT InPlayer);
    virtual ~CMagmaPlayer();

    INT GetPlayer() const { return Player; }
    magma::PageStack *GetPageStack() const { return Pages; }
    INT GetPackageCount() const { return Packages.size(); }
    // Without regard to case. None gives 0.
    magma::Package *FindPackage(const char *Name) const;                            // 0x1dc2f0
    bool GetPackages(TArray<magma::Package *> &Result) const;                       // 0x1dc5d0
    void DeletePackages();                                                          // 0x1dcdd0

    UViewport *Viewport;
    magma::PackageList Packages;
    magma::PageStack *Pages;
    INT Player;
};

// Vtable at VA 0x110db3e4.
class CMagmaManager : public magma::Manager {
public:
    CMagmaManager();
    virtual ~CMagmaManager();

    static void CreateInterpolator();                                               // 0x1db540
    void DestroyInterpolator();                                                     // 0x1dbac0
    void SetEngine(UEngine *InEngine) { Engine = InEngine; }
    bool SetViewport(UViewport *InViewport);                                        // 0x1db470
    // The first one of the client unless one was set.
    UViewport *GetViewport() const;                                                 // 0x1db9b0
    bool GetScreenSize(int &Width, int &Height);                                    // 0x1db4a0
    // The player whose turn it is.
    INT GetCurrentPlayer() const;                                                   // 0x1db9d0

    // None gives 0.
    CMagmaPlayer *FindPlayer(INT Player) const;                                     // 0x1db940
    bool AddPlayer(UViewport *InViewport, INT Player);                              // 0x1dcc20
    bool RemovePlayer(INT Player);                                                  // 0x1dc870
    magma::PageStack *GetPageStack(INT Player) const;                               // 0x1db970
    magma::PageStack *GetPageStack();                                               // 0x1dbd10

    magma::Package *FindPackage(const char *Name, INT Player) const;                // 0x1dc380
    magma::Package *LoadPackage(INT Player, const char *Directory, const char *FileName);  // 0x1dcea0
    bool UnloadPackage(INT Player, magma::Package *Package);                        // 0x1dc8d0
    bool UnloadPackage(INT Player, const char *Name);                               // 0x1dc990
    bool UnloadPackages(INT Player);                                                // 0x1dc9e0
    bool Serialize(FArchive &Ar, INT Player);                                       // 0x1dcaa0

    UEngine *Engine;
    UViewport *Viewport;
    TArray<CMagmaPlayer *> Players;
};

void CreateMagmaManager();                          // 0x1db350
void DestroyMagmaManager();                         // 0x1db370
CMagmaManager *GetMagmaManager();                   // 0x1db390, made on first use
extern bool bMagmaManagerExists;                    // 0x1120b700

#endif // CAMPAIGN_MAGMA_INTERFACE_MAGMA_MANAGER_H
