// versus_sbase_gadget_unique_id.cpp -- ASGadget::GetUniqueIDByClass
#include "versus_sbase_launchers_layout.h"

// The number the interface knows a gadget by, or 0 for a gadget it does not know.
INT ASGadget::GetUniqueIDByClass()
{
    if (IsA(ASGadChaffeGrenade::StaticClass()))
        return 1;
    if (IsA(ASGadFlareLauncher::StaticClass()))
        return 2;
    if (IsA(ASGadFlashBang::StaticClass()))
        return 3;
    if (IsA(ASGadFragGrenade::StaticClass()))
        return 4;
    if (IsA(ASGadPhosphoLauncher::StaticClass()))
        return 5;
    if (IsA(ASGadSmokeGrenade::StaticClass()))
        return 7;
    if (IsA(ASGadMultiPresDetectorLauncher::StaticClass()))
        return 17;
    if (IsA(ASGadMultiMinesLauncher::StaticClass()))
        return 10;
    if (IsA(ASGadNoiseEmitter::StaticClass()))
        return 11;
    if (IsA(ASGadStickyCam::StaticClass()))
        return 13;
    if (IsA(ASSpyBulletLauncher::StaticClass()))
        return 14;
    if (IsA(ASGadBackPack::StaticClass()))
        return 15;
    if (IsA(ASGadGasMask::StaticClass()))
        return 16;
    if (IsA(ASGadCamNetwork::StaticClass()))
        return 18;
    if (IsA(ASGadTazerLauncher::StaticClass()))
        return 19;
    return 0;
}
