// manager.cpp -- loads packages and holds the pages they show
#include "manager.h"
#include "areas.h"
#include "binary_reader.h"
#include "factories.h"
#include "markup_reader.h"
#include "render_state.h"

namespace magma {

// SetMenuSystem
void SetMenuSystem(Manager *manager)
{
    menuSystem = manager;
}

// DestroyMenuSystem
void DestroyMenuSystem()
{
    delete menuSystem;
    menuSystem = 0;
}

// CreateTimings
void CreateTimings()
{
    timingTable = new TimingTable;
}

// DestroyTimings
void DestroyTimings()
{
    delete timingTable;
    timingTable = 0;
}

// Manager::UnloadPackage
void Manager::UnloadPackage(Package *&package)
{
    packages.remove(package);
    delete package;
    package = 0;
}

// Manager::LoadPackage
Package *Manager::LoadPackage(const char *directory, const char *fileName)
{
    Package *package = GetObjectFactory()->CreatePackage(fileName);
    if (!package)
        return 0;

    String name = fileName;
    String extension = ".mgm";
    if (name.size() > extension.size()
        && name.substr(name.size() - extension.size(), extension.size()) == extension) {
        MarkupReader *reader = GetObjectFactory()->CreateMarkupReader(package, directory, packages);
        if (!reader) {
            delete package;
            return 0;
        }
        if (!reader->Load(fileName)) {
            delete package;
            delete reader;
            return 0;
        }
        package->Accept(*reader);
        if (!reader->GetErrorText().empty()) {
            delete package;
            delete reader;
            return 0;
        }
        delete reader;
    } else {
        BinaryReader *reader = GetObjectFactory()->CreateBinaryReader(package, directory, packages);
        if (!reader) {
            delete package;
            return 0;
        }
        if (!reader->Load(fileName)) {
            delete package;
            delete reader;
            return 0;
        }
        package->Accept(*reader);
        reader->Close();
        delete reader;
    }
    packages.push_back(package);
    renderState->SetCanvasSize(package->GetPageWidth(), package->GetPageHeight());
    return package;
}

// Manager::~Manager
Manager::~Manager()
{
    for (PackageList::reverse_iterator it = packages.rbegin(); it != packages.rend(); ++it)
        delete *it;
    packages.clear();
    DestroyRenderState();
    DestroyTimings();
}

// Manager::Manager
Manager::Manager()
    : pages(true, true), canvasWidth(640), canvasHeight(480)
{
    CreateRenderState();
    CreateTimings();
}

// GetHost
Host *GetHost()
{
    return host;
}

// SetHost
void SetHost(Host *value)
{
    host = value;
}

// DestroyHost
void DestroyHost()
{
    delete host;
    host = 0;
}

} // namespace magma
