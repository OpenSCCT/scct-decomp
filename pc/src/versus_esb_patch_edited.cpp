// versus_esb_patch_edited.cpp -- an ESBPatchActor builds its cloth again when its shape changed
#include "versus_esb_classes.h"

extern const TCHAR SBBuildReason_e1f60[];

// AESBPatchActor::VirtualSlot16, after a property was edited
void AESBPatchActor::VirtualSlot16()
{
    if (nbU != prevNbU || nbV != prevNbV || ULength != prevUlength || VLength != prevVlength
        || FixedTopLeft != prevTopLeftFixed || FixedTopRight != prevTopRightFixed
        || FixedBottomLeft != prevBottomLeftFixed || FixedBottomRight != prevBottomRightFixed
        || FixedTop != prevTopFixed || FixedBottom != prevBottomFixed
        || FixedLeft != prevLeftFixed || FixedRight != prevRightFixed) {
        Build(L"BUILD");
        prevNbU = nbU;
        prevNbV = nbV;
        prevUlength = ULength;
        prevVlength = VLength;
        prevTopLeftFixed = FixedTopLeft;
        prevTopRightFixed = FixedTopRight;
        prevBottomLeftFixed = FixedBottomLeft;
        prevBottomRightFixed = FixedBottomRight;
        prevTopFixed = FixedTop;
        prevBottomFixed = FixedBottom;
        prevLeftFixed = FixedLeft;
        prevRightFixed = FixedRight;
    }
    AActor::VirtualSlot16();
    if (!SoftBody)
        Build(SBBuildReason_e1f60);
    SoftBody->InitFromOwner();
}
