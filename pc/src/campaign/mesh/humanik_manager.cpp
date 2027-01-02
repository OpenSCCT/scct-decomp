// humanik_manager.cpp -- creates and releases the characters of HumanIK and their instances
#include "humanik_views.h"
#include "../core/memory_allocator.h"

class UEngine;
extern UEngine *GEngine;
extern FHumanIKManager *GHumanIKManager;        // 0x1120a9c4; the name is invented

// FHumanIKManager::Start: starts the library once. The name is invented.
void FHumanIKManager::Start()
{
    if (!bStarted) {
        FHumanIKSolver::Start();
        bStarted = true;
    }
}

// FHumanIKManager::Stop: ends the library when it has started. The name is invented.
void FHumanIKManager::Stop()
{
    if (bStarted) {
        FHumanIKSolver::Stop();
        bStarted = false;
    }
}

// FHumanIKManager::CreateCharacter: nothing before the library has started. The tag names the
// class, the method's name is invented.
FHumanIKCharacter *FHumanIKManager::CreateCharacter()
{
    FHumanIKCharacter *Character = 0;
    if (bStarted) {
        NumCharacters++;
        Character = new(L"mostCharacter") FHumanIKCharacter;
    }
    return Character;
}

// FHumanIKManager::CreateInstance: nothing before the library has started. The tag names the class,
// the method's name is invented.
FHumanIKInstance *FHumanIKManager::CreateInstance(FHumanIKCharacter *Character)
{
    FHumanIKInstance *Instance = 0;
    if (bStarted) {
        NumInstances++;
        Instance = new(L"mostCharacterInstance") FHumanIKInstance(Character);
    }
    return Instance;
}

// DeleteHumanIKManager: the next use makes a new one. The name is invented.
void DeleteHumanIKManager()
{
    delete GHumanIKManager;
    GHumanIKManager = 0;
}

// FHumanIKManager::ReleaseCharacter: without an engine the last one to go ends the library too. The
// name is invented.
void FHumanIKManager::ReleaseCharacter(FHumanIKCharacter *Character)
{
    if (bStarted) {
        NumCharacters--;
        delete Character;
        if (!GEngine && !NumInstances && !NumCharacters) {
            Stop();
            DeleteHumanIKManager();
        }
    }
}
